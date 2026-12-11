/* Toy Commander's bonus levels: the Christmas and Summer levels of the Dream On demo discs (volumes 4 and 16), played
 * from the player's own copies. scripts/import_bonus.py copies them from the disc images into the folder game.json
 * "loose_dir" names beside the disc ("Bonus"): SCENE\NOEL2.GHQ, SCENE\GPSUMMER.GHQ, SCENE\BEACHBOY.GHQ, and per level
 * and language <LEVEL>_<ENG|FR|DEU|ESP>.TXT, the demo's own text lines for it. The kit lays that folder over the
 * disc (runtime/gdi.c), so the game's own loader reads the levels. With no folder, or none of the three levels in it,
 * nothing here changes anything and no prompt shows.
 *
 * Where they play: in the slot the demo disc itself gave each (NOEL2 Training's 1,1; GPSUMMER Grand Prix's 2,2;
 * BEACHBOY Dogfights' 7,2). The game keys a level's name and briefing text (29 / 99 + slot), its end messages (from
 * 251 by group and number), its par time and its record (group * 8 + number - 1) by that slot, and the demo's scripts
 * were made for those, so a new slot would show other levels' text. The retail level of the slot is left as it was:
 *   - the level's file: only while a bonus level is chosen, g_scenePath names the bonus file in place of the slot's;
 *   - text: the demo's lines are laid over g_textStrings only while the bonus set shows or a bonus level runs, and the
 *     retail lines go back after (a language change reloads them, and the lines are laid again);
 *   - records and progress: Level_RecordResult leaves them as they were for a bonus level (coop.c's wrapper), and the
 *     game's save and load (wrapped below) always see the retail ones.
 *
 * The switch: on the Kitchen's level select (group 1, always open), Y (pad Y, mouse wheel, Tab) swaps the seven
 * missions for the bonus set: entries 1..3 are the bonus levels present, in the order Christmas, Summer Grand Prix,
 * Sea trash and sun, open, with empty Hall of Fame tables; the other entries show locked. Picking entry k plays bonus
 * level k in its own slot. Y again, or leaving the Kitchen for the house map, shows the normal missions. While the set
 * shows, the Kitchen's records 8..14 and its progress word are swapped for the bonus ones; they go back before any
 * level starts and around every save or load. */
#include "game.h"
#include "platform.h"
#include "game_log.h"
#include "bonus_levels.h"
#include "mp_balance.h"

#define MENU_Y 0x8u /* the menu's pressed bit for Y (coop.c); the level select never tests it */
#define KITCHEN 1
#define LEVELS 3
#define LINES_MAX 48
#define TEXT_BYTES 16384

typedef struct BonusDef {
    const char *file; /* SCENE\<file>.GHQ, <file>_<LANG>.TXT */
    s32 group, number; /* the slot the demo disc gave it */
} BonusDef;

static const BonusDef k_defs[LEVELS] = {{"NOEL2", 1, 1}, {"GPSUMMER", 2, 2}, {"BEACHBOY", 7, 2}};
static const char *const k_langs[4] = {"ENG", "FR", "DEU", "ESP"};

static int g_count = -1;                 /* bonus levels present; -1 before the first look */
static const BonusDef *g_entries[LEVELS]; /* entry k + 1 of the bonus set */
static int g_on;                         /* the bonus set shows on the Kitchen's level select */
static const BonusDef *g_running;        /* the chosen bonus level, until another scene is chosen */

/* Text laid over g_textStrings: id, the retail pointer, ours. */
static int g_textOn;
static s32 g_textLang = -1;
static int g_textCount;
static s32 g_textId[LINES_MAX];
static const char *g_textOld[LINES_MAX];
static const char *g_textNew[LINES_MAX];
static char g_text[TEXT_BYTES];

/* The Kitchen's records and progress word while the bonus set shows. */
static int g_shown;
static LevelRecord g_savedRecords[7];
static u16 g_savedFlags;

static void find_levels(void)
{
    const char *dir = host_loose_dir();
    g_count = 0;
    if (dir == NULL) return;
    for (int i = 0; i < LEVELS; i++) {
        char path[600];
        FILE *f = NULL;
        snprintf(path, sizeof path, "%s\\SCENE\\%s.GHQ", dir, k_defs[i].file);
        if (fopen_s(&f, path, "rb") == 0 && f != NULL) {
            fclose(f);
            g_entries[g_count++] = &k_defs[i];
        }
    }
    game_log_line("bonus: %d bonus levels in %s", g_count, dir);
}

int BonusLevels_Count(void)
{
    if (g_count < 0) find_levels();
    return g_count;
}

int BonusLevels_On(void) { return g_on; }

int BonusLevels_Running(void) { return g_running != NULL; }
const char *BonusLevels_RunningFile(void) { return g_running != NULL ? g_running->file : NULL; }
const char *BonusLevels_EntryFile(int number)
{
    return g_on && number >= 1 && number <= g_count ? g_entries[number - 1]->file : NULL;
}

/* Small text helpers of our own: game.h names the game's string functions after the C library's. */
static u32 text_len(const char *s)
{
    u32 n = 0;
    while (s[n] != '\0') n++;
    return n;
}

static s32 text_id(const char *s) /* "NNN:..." -> NNN; -1 without the colon */
{
    s32 v = 0;
    for (; *s >= '0' && *s <= '9'; s++) v = v * 10 + (*s - '0');
    return *s == ':' ? v : -1;
}

static const char *after_colon(const char *s)
{
    while (*s != '\0' && *s != ':') s++;
    return *s == ':' ? s + 1 : s;
}

/* ---- Text ---- */

static void text_add(s32 id, const char *text)
{
    if (id < 0 || id >= 0x200 || text == NULL || g_textCount >= LINES_MAX) return;
    g_textId[g_textCount] = id;
    g_textOld[g_textCount] = g_textStrings[id];
    g_textNew[g_textCount] = text;
    g_textStrings[id] = text;
    g_textCount++;
}

/* The line of id in the level's file, already in g_text; NULL when the file has none. */
static const char *file_line(const char *lines, s32 id)
{
    for (const char *p = lines; p != NULL && *p != '\0'; p += text_len(p) + 1) {
        if (text_id(p) == id) return after_colon(p);
    }
    return NULL;
}

/* Reads <dir>\<file>_<lang>.TXT into g_text from *at as "NNN:text\0" strings ending in an empty one; its start. */
static const char *read_lines(const BonusDef *def, s32 lang, u32 *at)
{
    char path[600];
    FILE *f = NULL;
    char *start = g_text + *at, *out = start;
    char *end = g_text + TEXT_BYTES - 2;
    int c;
    snprintf(path, sizeof path, "%s\\%s_%s.TXT", host_loose_dir(), def->file, k_langs[lang & 3]);
    if (fopen_s(&f, path, "rb") != 0 || f == NULL) {
        *start = '\0';
        *at += 1;
        return start;
    }
    while ((c = fgetc(f)) != EOF && out < end - 4) {
        if (c == 0xa3) { /* a line starts: "\xa3NNN:text" */
            if (out > start && out[-1] != '\0') *out++ = '\0';
            continue;
        }
        if (c == '\r' || c == '\n') {
            if (out > start && out[-1] != '\0') *out++ = '\0';
            continue;
        }
        *out++ = (char)c;
    }
    fclose(f);
    if (out > start && out[-1] != '\0') *out++ = '\0';
    *out++ = '\0';
    *at = (u32)(out - g_text);
    return start;
}

static void text_apply(void)
{
    u32 at = 0;
    const char *lines[LEVELS];
    s32 lang = g_language >= 0 && g_language < 4 ? g_language : 0;
    g_textCount = 0;
    for (int k = 0; k < g_count; k++) lines[k] = read_lines(g_entries[k], lang, &at);
    /* the level select's entry k + 1 of the Kitchen: its name (30 + k) and briefing (100 + k), from the level's slot */
    for (int k = 0; k < g_count; k++) {
        s32 slot = (g_entries[k]->group - 1) * 8 + g_entries[k]->number;
        const char *name = file_line(lines[k], slot + 29), *desc = file_line(lines[k], slot + 99);
        text_add(30 + k, name != NULL ? name : g_textStrings[slot + 29]);
        text_add(100 + k, desc != NULL ? desc : g_textStrings[slot + 99]);
    }
    /* each level's own lines, as the demo disc has them */
    for (int k = 0; k < g_count; k++) {
        for (const char *p = lines[k]; *p != '\0'; p += text_len(p) + 1) {
            if (text_id(p) >= 0) text_add(text_id(p), after_colon(p));
        }
    }
    g_textLang = lang;
    g_textOn = 1;
}

static void text_restore(void)
{
    for (int i = g_textCount - 1; i >= 0; i--) {
        if (g_textStrings[g_textId[i]] == g_textNew[i]) g_textStrings[g_textId[i]] = g_textOld[i];
    }
    g_textCount = 0;
    g_textOn = 0;
}

/* ---- The Kitchen's records ---- */

static void records_show(void)
{
    u16 flags = g_progressFlags[KITCHEN - 1] & 0xc000u; /* number 8 kept */
    for (int n = 1; n <= 7; n++) {
        LevelRecord *r = &g_levelRecords[KITCHEN * 8 + n - 1];
        g_savedRecords[n - 1] = *r;
        if (n <= g_count) {
            const char *first = g_textStrings[RECORD_TEXT_LEVEL_NAME + KITCHEN]; /* as Record_Setup fills it */
            r->times[0] = r->par_time;
            for (int c = 0; c < RECORD_NAME_LEN; c++) r->names[0][c] = '\0';
            for (int c = 0; first != NULL && c < RECORD_NAME_LEN - 1 && first[c] != '\0'; c++) r->names[0][c] = first[c];
            for (int i = 1; i < RECORD_SCORE_COUNT; i++) {
                r->times[i] = RECORD_TIME_DEFAULT;
                r->names[i][0] = r->names[i][1] = r->names[i][2] = '.';
                r->names[i][3] = '\0';
            }
            flags |= (u16)(LEVEL_STATE_OPEN << (LEVEL_STATE_BITS * (n - 1)));
        }
    }
    g_savedFlags = g_progressFlags[KITCHEN - 1];
    g_progressFlags[KITCHEN - 1] = flags;
    g_shown = 1;
}

static void records_restore(void)
{
    if (!g_shown) return;
    for (int n = 1; n <= 7; n++) g_levelRecords[KITCHEN * 8 + n - 1] = g_savedRecords[n - 1];
    g_progressFlags[KITCHEN - 1] = g_savedFlags;
    g_shown = 0;
}

/* Lays the text and the records as the state wants them. */
static void sync(void)
{
    int want_text = g_count > 0 && (g_on || g_running != NULL);
    int want_records = g_count > 0 && g_on && g_running == NULL;
    if (g_textOn && (!want_text || g_textLang != g_language ||
                     (g_textCount > 0 && g_textStrings[g_textId[0]] != g_textNew[0]))) {
        text_restore(); /* also after a language change: those pointers are the new language's own */
    }
    if (want_text && !g_textOn) text_apply();
    if (g_shown && !want_records) records_restore();
    if (want_records && !g_shown) records_show();
}

/* ---- Menu ---- */

void BonusLevels_MenuInput(void)
{
    const Viewport *active = g_activeViewport;
    int select = (g_menuFlags & MENU_FLAG_LEVEL_SELECT) != 0;
    if (BonusLevels_Count() == 0) return;
    if (select) g_running = NULL; /* back on the level select: no level is loaded */
    if ((g_menuFlags & MENU_FLAG_MAIN_MENU) != 0 || (select && g_menuRecordGroup != KITCHEN)) g_on = 0;
    if (select && g_menuRecordGroup == KITCHEN && active != NULL && active->pad_status == PAD_STATUS_READY &&
        active->input_map != NULL && (active->input_map->pressed & MENU_Y) != 0) {
        g_on = !g_on;
        game_log_line("bonus: level select shows the %s missions", g_on ? "bonus" : "normal");
    }
    sync();
}

int BonusLevels_DrawPrompt(int level_select)
{
    if (!level_select || BonusLevels_Count() == 0 || g_menuRecordGroup != KITCHEN) return 0;
    /* Top left, the one corner of the level select the game leaves empty (Hall of Fame and Ok/Back are along the
     * bottom, the boss time and vehicles on the right); the coin is drawn 40 pixels right of and below its x, y. */
    if (!Coop_DrawYCoin(-10, -8)) {
        Menu_DrawShadowText("Y", 0, 0u, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1, 0.8f, 24.0f, 22.0f, 0.98999995f);
    }
    Menu_DrawShadowText(g_on ? "Normal missions" : "Summer and Christmas", 0, 0u, TEXTBOX_COLOR_DEFAULT,
                        TEXTBOX_COLOR_SHADOW, 1, 0.8f, 58.0f, 22.0f, 0.98999995f);
    return 1;
}

/* ---- Choosing a level ---- */

void BonusLevels_Select(s32 *group, s32 *number)
{
    if (BonusLevels_Count() == 0) return;
    if (g_on && *group == KITCHEN && *number >= 1 && *number <= g_count) {
        g_running = g_entries[*number - 1];
        *group = g_running->group;
        *number = g_running->number;
    } else if (g_running == NULL || *group != g_running->group || *number != g_running->number) {
        g_running = NULL;
    }
    sync();
}

void BonusLevels_Selected(void)
{
    char *base = g_scenePath, *p;
    if (g_running == NULL) return;
    for (p = g_scenePath; *p != '\0'; p++) {
        if (*p == '\\' || *p == '/' || *p == ':') base = p + 1;
    }
    snprintf(base, sizeof g_scenePath - (size_t)(base - g_scenePath), "%s.SCC", g_running->file);
    game_log_line("bonus: (%d,%d) plays %s from the bonus folder", (int)g_running->group, (int)g_running->number,
                  g_running->file);
}

/* ---- The game's save and load see the retail records ---- */

s32 BonusLevels_BuildSettings(void)
{
    s32 r;
    records_restore();
    r = Save_BuildSettings();
    sync();
    return r;
}

s32 BonusLevels_BuildProgress(void)
{
    s32 r;
    records_restore();
    r = Save_BuildProgress();
    sync();
    return r;
}

s32 BonusLevels_LoadSettings(void)
{
    s32 r;
    records_restore();
    r = Save_LoadSettings();
    MusicModes_ClampLoaded();
    sync();
    return r;
}

s32 BonusLevels_LoadProgress(void)
{
    s32 r;
    records_restore();
    r = Save_LoadProgress();
    sync();
    return r;
}

void BonusLevels_NewGame(void)
{
    records_restore();
    Save_NewGame();
    sync();
}
