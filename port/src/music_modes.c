/* Toy Commander: two more choices for the Sound options' music (the user, 2026-11-14: "sequential" and "sequential
 * random"; when a song ends a new one plays). The game's option (g_optMusicTrack, saved as one byte at the settings'
 * 0x000) has 12 choices: 0 Random and 1 Sequential (one song per level, picked by RandomSlot_Pick at the level's
 * start: FrontEnd_Command 0x0e), 2..11 one of the ten songs. When a song ends the game's Cdda_Update stops the drive
 * and nothing more plays. Added:
 *   12 "Sequential non-stop": the songs in order, the next one starting as each ends.
 *   13 "Random non-stop": the songs in a random order (each once before any again, never the same twice running),
 *      the next one starting as each ends.
 * Choices 0..11 are untouched: every function here only calls the game's own for them (and outside the music), so
 * old saves load as they were and single-player plays as before. A save holding 12 or 13 read by an older build plays
 * song 10 or 11 (RandomSlot_Pick's mode - 2), a slot past the ten: the music would be silent there, nothing else.
 * The random order uses its own generator, not the game's rand(), so a song ending never moves the game's random
 * numbers (recordings stay as they are). Log: "music: ...".
 * Test: --music-test-mode M sets the option to M at the first level start (scripted runs; no player setting). */

#include "game.h"
#include "platform.h"
#include "game_log.h"
#include "mp_balance.h"

#define SONGS 10       /* RANDOM_SLOT_COUNT: the disc's ten songs */
#define CHOICES 12     /* the game's */
#define SEQ_NONSTOP 12
#define RANDOM_NONSTOP 13

static s32 g_seqNext;               /* the next song in order */
static u32 g_rng;                   /* xorshift state; 0 = not seeded yet */
static u8 g_bag[SONGS], g_bagN;     /* the random order's songs left */
static s32 g_last = -1;             /* the last song picked */
static s32 g_picked = -1;           /* the song FrontEnd_Command just gave for a non-stop choice */
static s32 g_ours = -1;             /* the song playing for a non-stop choice; -1 = not ours */
static s32 g_oursDisc = -1;         /* its drive request (Cdda_GetRequest) */
static int g_logged;

static s32 mode_now(void)
{
    return (g_menuFlags & MENU_FLAG_SOUND_OPTIONS) != 0 ? g_optMusicTrackEdit : g_optMusicTrack;
}

static u32 rng(void)
{
    u32 x = g_rng;
    x ^= x << 13, x ^= x >> 17, x ^= x << 5;
    return g_rng = x;
}

static s32 pick(s32 mode)
{
    s32 s;
    if (mode == SEQ_NONSTOP) {
        s = g_seqNext;
        g_seqNext = (g_seqNext + 1) % SONGS;
    } else {
        int i;
        if (g_rng == 0) g_rng = (g_gameTime * 2654435761u) | 1u;
        if (g_bagN == 0) {
            for (i = 0; i < SONGS; i++) g_bag[i] = (u8)i;
            g_bagN = SONGS;
        }
        i = (int)(rng() % g_bagN);
        if (g_bag[i] == g_last && g_bagN > 1) i = (i + 1) % g_bagN;
        s = g_bag[i];
        g_bag[i] = g_bag[--g_bagN];
    }
    g_last = s;
    return s;
}

/* 0x0e: the level's song (g_optMusicTrack); 0x75: the Sound options' song (g_optMusicTrackEdit). */
s32 MusicModes_FrontEndCommand(s32 cmd, int *handled)
{
    s32 mode;
    *handled = 0;
    static int s_test;
    if (cmd != 0x0e && cmd != 0x75) return 0;
    if (!s_test) {
        const char *v = host_arg("--music-test-mode");
        s_test = 1;
        if (v != NULL && atoi(v) >= 0 && atoi(v) <= RANDOM_NONSTOP) {
            g_optMusicTrack = g_optMusicTrackEdit = atoi(v);
            game_log_line("music: test mode %d", (int)g_optMusicTrack);
        }
    }
    mode = cmd == 0x0e ? g_optMusicTrack : g_optMusicTrackEdit;
    if (mode != SEQ_NONSTOP && mode != RANDOM_NONSTOP) return 0;
    *handled = 1;
    g_picked = pick(mode);
    return g_picked;
}

void MusicModes_Play(s32 track)
{
    Music_Play(track);
    g_ours = track == g_picked && track >= 0 && track < SONGS ? track : -1;
    g_picked = -1;
    g_oursDisc = g_ours >= 0 ? Cdda_GetRequest() : -1;
    if (g_ours >= 0 && g_logged < 40) {
        g_logged++;
        game_log_line("music: mode %d (%s) plays song %d", (int)mode_now(),
                      mode_now() == SEQ_NONSTOP ? "sequential non-stop" : "random non-stop", (int)track);
    }
}

/* The drive's song ended (Cdda_Update cleared the request): for a non-stop choice the next one starts at once, so
 * the game never sees the music stopped. */
void MusicModes_CddaUpdate(void)
{
    s32 before = Cdda_GetRequest(), mode;
    Cdda_Update();
    if (g_ours < 0 || before == -1 || before != g_oursDisc || Cdda_GetRequest() != -1) return;
    mode = mode_now();
    if (mode != SEQ_NONSTOP && mode != RANDOM_NONSTOP) {
        g_ours = -1;
        return;
    }
    if (g_logged < 40) {
        g_logged++;
        game_log_line("music: song %d ended, mode %d: the next starts", (int)g_ours, (int)mode);
    }
    g_picked = pick(mode);
    MusicModes_Play(g_picked);
}

/* The game's own helper of Menu_DrawSoundOptions (static there): the music volume to the CD audio. */
static void apply_music_volume(void)
{
    if (g_optStereo == 0) Cdda_SetVolume(sh4_ftrc((f32)g_optMusicVolumeEdit));
    else Cdda_SetVolume(g_optMusicVolumeEdit);
}

/* The game's Menu_DrawSoundOptions (8c02c998) with the music selector's two more choices. */
void MusicModes_DrawSoundOptions(void)
{
    /* LANGUAGE_ENGLISH, _FRENCH, _GERMAN, _SPANISH (g_language, as the disc's text files) */
    static const char *const k_more[4][2] = {{"Sequential non-stop", "Random non-stop"},
                                             {"S\xE9quentiel continu", "Al\xE9" "atoire continu"},
                                             {"Reihenfolge endlos", "Zufall endlos"},
                                             {"Secuencial continuo", "Aleatorio continuo"}};
    const char *labels[CHOICES + 2];
    s32 label_count;
    int lang = g_language >= 0 && g_language < 4 ? g_language : 0;

    Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);
    if (g_launcherMode == 0) {
        labels[0] = g_textStrings[189];
        labels[1] = g_textStrings[190];
        Menu_DrawOptionSelector(&g_optStereo, 2, labels, 2, 600.0f, 263.0f, 0.7f);
        if (g_optStereoApplied != g_optStereo) {
            g_optStereoApplied = g_optStereo;
            Sound_SetStereo(g_optStereo);
            Sound_ApplyStereo();
        }
    }
    apply_music_volume();
    if (g_launcherMode == 0) {
        for (int i = 0; i < CHOICES; i++) labels[i] = g_textStrings[192 + i];
        labels[SEQ_NONSTOP] = k_more[lang][0];
        labels[RANDOM_NONSTOP] = k_more[lang][1];
        label_count = CHOICES + 2;
    } else {
        labels[0] = g_textStrings[195];
        label_count = 1;
    }
    Menu_DrawOptionSelector(&g_optMusicTrackEdit, label_count, labels, 0, 600.0f, 143.0f, 0.7f);
    Menu_DrawSlider(&g_optMusicVolumeEdit, 0x7f, 1, 400.0f, 600.0f, 203.0f, 0.7f);
    apply_music_volume();
}

/* A saved music choice this build does not have (past 13, e.g. a damaged save) is read as 0, Random, so the game never
 * indexes its song lists with it. Choices 0..13 load as they are. */
void MusicModes_ClampLoaded(void)
{
    if (g_optMusicTrack < 0 || g_optMusicTrack > RANDOM_NONSTOP || g_optMusicTrackEdit < 0 ||
        g_optMusicTrackEdit > RANDOM_NONSTOP) {
        game_log_line("music: saved choice %d is not one of 0..%d; Random", (int)g_optMusicTrack, RANDOM_NONSTOP);
        g_optMusicTrack = g_optMusicTrackEdit = 0;
    }
}
