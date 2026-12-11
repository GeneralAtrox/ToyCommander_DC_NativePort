/* A second mission's resources in a battle arena: step 5 of the battle bots design (.work\bots16\design, "Real
 * bosses and Huggy Bear"). It loads a mission's resources and, with ENT, spawns a copy of one of its entities
 * (the boss copy, at the end of this file).
 *
 * In play (Boss streak, 2026-11-14): with Boss streak on in a battle (BattleAi_BossCopyWanted, battle_ai.c), the
 * final duel's eight units of aire08Boss are loaded and copied as below, then parked: halted, out of the views'
 * lists, no player's. They are the ladder of the streaks, in order (k_ladder): 117 Cyclone, 118 Roly Poly, 120
 * Vroom-Vroom, 121 Blackjack, 122 Buggy-Wug, 123 Peggy, 124 Sir Aldarak XIII, 112 Huggy Bear.
 * GuestScene_BossUnit(rung) gives battle_ai.c a copy's entity id, and a player whose streak reached that rung drives
 * it. The whole mission's textures do not fit beside an arena's (2.31 MB), so in play only the textures the eight
 * need are loaded: the fixed list k_playTex (118 textures, 589,436 bytes; the survey's union), loaded on the arena's
 * load screen. Measured 2026-11-14 on MAGNUS: the arenas alone use 2,298,542 (arena 3) to 2,803,118 (arena 7) bytes
 * of the kit's 4,508,672, the same at 2 and at 16 players; with the eight, 3,392,554 at most, 1,116,118 under the cap
 * (854,000 beyond the 256 KB load margin). A boss any of whose textures did not load is not offered (g_bossTexOk).
 * The load is 13 to 19 ms of the load screen, the textures' upload 1.7 to 3.8 ms of that.
 *
 * --guest-scene NAME[,ENT] (tests only; the copy is then placed in front of player 1 instead): when a battle arena's entities spawn (Coop_SpawnEntities, before the
 * game's World_SpawnEntities), \SCENE\NAME.GHQ is loaded into a resource buffer of its own (g_guestBuf, port
 * memory: after the arena's tables, 1.3 MB is left, too little for a mission's 1.2 MB of texture images to pass
 * through on their way to video memory). The game's loader
 * (Ghq_LoadScene, here guest_ghq_load) and its load-time resolvers bind meshes, effects, sound definitions and fonts against
 * g_levelWorld itself, so the arena's world is set aside for the load: g_levelWorld is cleared, given a block of
 * the resource buffer for the guest's global variables, loaded, copied out to g_guest, and the arena's world put
 * back as it was. The guest's textures go to video memory. Its sound bank and sound definitions are not loaded
 * (guest_ghq_load says why). g_demoData, g_gameMode and g_activeFont, which the loader may change, are restored.
 *
 * Before loading, the guest's entries are measured (the unpacked sizes in its HQR headers); a guest that would
 * not fit its buffer is not loaded, since the game's loader ends the program when it runs out.
 *
 * Unloading: the arena's Ghq_FreeScene (8c041c08, wrapped by GuestScene_FreeScene) frees only the arena's
 * textures and sound bank, so the wrapper frees the guest's texture surfaces and sound bank first. The guest's
 * buffer is reused by the next load. A restart of the same
 * arena does not reload the scene, and the guest stays loaded with it.
 *
 * Log: "guest-scene: ..." lines: what it took (resource buffer, video memory), its table counts, and with ENT
 * the entity's description: kind, layers and the ids its kind data, unit definition and weapons use.
 *
 * Without the option nothing here runs, and GuestScene_FreeScene only calls Ghq_FreeScene. */
#include "game.h"
#include "platform.h"
#include "game_log.h"

#define GUEST_VARS 0x10000u   /* the guest's global variables block */
#define GUEST_SLACK 0x20000u  /* resource buffer kept free beyond the guest's measured size */

#define GUEST_BUF 0x300000u   /* the guest's own resource buffer */
#define GUEST_HEAP 0x300000u  /* the arena's scratch heap while a boss copy is joined (the game's is 0xd4800) */
#define PLAY_GUEST "aire08Boss"   /* the boss copies of Boss streak */
#define BOSSES 8
static const s32 k_ladder[BOSSES] = {117, 118, 120, 121, 122, 123, 124, 112}; /* the rungs' entities, in order */
#define VRAM_MARGIN 0x40000u  /* in play a texture is loaded only with this much video memory still free */
#define VRAM_CAP (4403u * 1024u) /* of the kit's texture memory */
#define TEX_MAX 1024
enum { LOAD_ALL, LOAD_TABLES, LOAD_USED }; /* guest_ghq_load: every texture (tests); none, nor fonts; g_texUse's */
static u8 g_texUse[TEX_MAX];  /* in play: the guest textures the boss copy needs (id - 1), from a tables-only load */
static u8 g_texLoaded[TEX_MAX]; /* the guest textures loaded to video memory (the ones to free) */
static int g_texLeft;        /* of those, left out for want of video memory: the copy is then not offered */
static const u8 *g_fxLo, *g_fxHi; /* the guest's effects table in its buffer */
static f32 g_texMs[TEX_MAX];  /* each guest texture's load to video memory, ms (the survey's on-demand cost) */
static f32 g_readMs, g_loadMs; /* the texture entry's read from the disc; the whole guest load */
__declspec(dllimport) int __stdcall QueryPerformanceCounter(long long *count);
__declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long *freq);
static double now_ms(void)
{
    long long t, f;
    QueryPerformanceCounter(&t);
    QueryPerformanceFrequency(&f);
    return (double)t * 1000.0 / (double)f;
}
/* PLAY_GUEST's textures the eight boss copies draw with: the union a full test load prints (--guest-scene
 * aire08Boss,112 --guest-boss-survey 1: "guest-scene: survey union ids ..."). */
static const u16 k_playTex[] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,90,91,92,93,94,95,98,99,101,102,104,106,107,108,111,112,113,190,191,192,193,194,195,199,200,201,202,203,204,206,207};

int BattleAi_BossCopyWanted(void);
static int g_bossAuto;        /* loaded for Boss streak, not by --guest-scene: the copies are parked */
static s32 g_bossIds[BOSSES]; /* each rung's parked copy in this arena (0: none, or its textures did not all load) */
static u8 g_bossTexOk[BOSSES]; /* every texture the rung's boss draws with is loaded */
static int g_bossSpawnN;      /* copies spawned in this arena so far (GuestScene_BossSpawned) */
static Entity *g_lit[BOSSES]; /* the copies drawn under their mission's rule (GuestScene_MeshNodeDraw) */
static int g_litN;

static Entity *g_pinned; /* --guest-boss-close: the placed unit, held at g_pinXf */
static Transform g_pinXf;
static GameWorld g_guest;              /* the guest's world, once loaded */
static u8 g_guestBuf[GUEST_BUF];       /* what the guest keeps; the arena's resource buffer is not touched */
/* The level world's scratch heap (World_InitLevel: World_InitHeap(0xd4800)) has no end check: World_AllocMeshScratch
 * gives each entity on the mesh list its vertex-light areas from it, and each frame's mesh lighting appends past them
 * (MeshPoly_LightVertices*, g_scratchCur). With the boss copies joined to an arena of 15 bots it ran past the heap's end
 * on the scene's first update (2026-11-14: the user's multiplayer pause menu showed "!" and quote marks for "Continue"
 * and no "Pause" title), into the language text (g_textBuf, the next block Mem_AllocAligned gave), so every text id
 * under the overrun read lighting colour words. While a boss copy is joined the arena takes this heap instead; its own
 * comes back with the scene (GuestScene_FreeScene). Level_Begin starts the scratch cursors from WorldMemory.heap after
 * the spawn, which comes after guest_load. */
static int g_merged; /* merge() joined the guest (defined with the other join state below) */
static u8 g_guestHeap[GUEST_HEAP];
static u8 *g_heapSaved;
static u32 g_heapSizeSaved, g_heapPeak;

static void heap_swap(int to_guest)
{
    WorldMemory *m = &g_levelWorld.mem;
    if (to_guest && g_heapSaved == NULL) {
        g_heapSaved = m->heap, g_heapSizeSaved = m->heap_size, g_heapPeak = 0u;
        memset(g_guestHeap, 0, sizeof g_guestHeap);
        m->heap = m->heap_cur = m->heap_mark = g_guestHeap;
        m->heap_size = (u32)sizeof g_guestHeap;
        game_log_line("guest-scene: the arena's scratch heap is %u bytes while the boss copy is joined (its own %u)",
                      (unsigned)sizeof g_guestHeap, (unsigned)g_heapSizeSaved);
    } else if (!to_guest && g_heapSaved != NULL) {
        game_log_line("guest-scene: scratch heap given back; %u of %u bytes were used at most", (unsigned)g_heapPeak,
                      (unsigned)sizeof g_guestHeap);
        m->heap = m->heap_cur = m->heap_mark = g_heapSaved;
        m->heap_size = g_heapSizeSaved;
        g_heapSaved = NULL;
    }
}

/* The highest byte of the borrowed heap written so far (it starts zeroed): a line at each 64 KB more, and a warning in
 * its last 64 KB. */
static void heap_check(void)
{
    u32 n = (u32)sizeof g_guestHeap;
    if (g_heapSaved == NULL || g_levelWorld.mem.heap != g_guestHeap) return;
    while (n > g_heapPeak && g_guestHeap[n - 1] == 0) n--;
    if (n < g_heapPeak + 0x10000u) return;
    g_heapPeak = n;
    game_log_line("guest-scene: scratch heap %u of %u bytes used at most%s", (unsigned)n, (unsigned)sizeof g_guestHeap,
                  n + 0x10000u > sizeof g_guestHeap ? " (WARNING: near its end)" : "");
}
static u32 g_guestUsed;
static const SceneHeader *g_guestFor;  /* the arena's scene data it was loaded after; NULL: none loaded */

static void close_ghq(void)
{
    FileHandle file = g_ghqFile.file;
    if (g_fileFromHqr != 0u) {
        HqrFs_Close(file);
        g_fileFromHqr = 0u;
    } else if (file != 0) {
        if (g_fsUseGdrom != 0) Fs_Close(file);
        else HostFile_Close(file);
    }
}

/* The unpacked bytes of the GHQ's entries 0..GHQ_FONTS; 0 when it can't be opened. */
static u32 guest_need(const char *path)
{
    HqrEntryHeader h;
    u32 e[GHQ_FONTS + 1], base, keep, peak;
    g_ghqFile.offsets = g_ghqOffsets;
    if (Hqr_Open(path, &g_ghqFile) == 0) return 0;
    for (s32 i = 0; i <= GHQ_FONTS; i++) {
        u32 n = i < g_ghqFile.count ? Hqr_ReadEntryHeader(&g_ghqFile, i, &h) : 0u;
        e[i] = (s32)n > 0 ? n + 4u : 0u;
    }
    close_ghq();
    /* Ghq_LoadScene keeps the header (0) and the tables (3..8); the texture images (1) and the sound bank (2) are read
     * into the free space only while they go to video memory and sound RAM. GUEST_SLACK covers the texture list and
     * the sound records it keeps. The most in use at once: */
    base = e[0] + GUEST_SLACK;
    keep = base + e[3] + e[4] + e[5] + e[6] + e[8]; /* no sound bank (2) or sound definitions (7): guest_ghq_load */
    peak = keep;
    if (base + e[1] > peak) peak = base + e[1];
    game_log_line("guest-scene: %s entries %u %u %u %u %u %u %u %u %u: keeps %u, at most %u at once", path,
                  (unsigned)e[0], (unsigned)e[1], (unsigned)e[2], (unsigned)e[3], (unsigned)e[4], (unsigned)e[5],
                  (unsigned)e[6], (unsigned)e[7], (unsigned)e[8], (unsigned)keep, (unsigned)peak);
    return peak;
}

/* Ghq_LoadScene (8c0417f4) for a guest: the header, textures and tables, without the sound bank and the sound
 * definitions (an arena's sound RAM has no room for a mission's bank: the game's loader stops at "Can't load sound
 * bank for Mission"), the system textures or demo data. A guest's sound ids are not usable: whatever of the guest
 * an arena uses takes the arena's own sounds. */
static u32 guest_ghq_load(const char *path, int mode)
{
    int loaded = 0;
    s32 first = -1;
    GameWorld *world = g_world;
    u32 r8_entry = sh4_r(8), bytes;
    const u32 *offsets;
    u8 *table;
    g_ghqFile.offsets = g_ghqOffsets;
    if (Hqr_Open(path, &g_ghqFile) == 0) return 0u;
    world->mem.scene_data = Ghq_LoadTable(GHQ_SCENE_DATA, NULL);
    Scene_ApplyHeader(path);
    bytes = (u32)world->texture_count * SPRITE_TEXTURE_SIZE;
    world->textures = (SpriteTexture *)ResBuf_Alloc(bytes);
    Mem_Zero(world->textures, bytes);
    table = g_resBufCur;
    {
        double t0 = now_ms();
        if (mode != LOAD_TABLES) Ghq_LoadEntry(&g_ghqFile, GHQ_TEXTURES, table);
        g_readMs = (f32)(now_ms() - t0);
    }
    sh4_set_r(8, (u32)(uintptr_t)Debug_Alert);
    offsets = (const u32 *)(table + 4);
    g_texLeft = 0;
    memset(g_texLoaded, 0, sizeof g_texLoaded);
    for (s32 i = 0; mode != LOAD_TABLES && i < world->texture_count; i++) {
        if (mode == LOAD_USED && !(i < TEX_MAX && g_texUse[i])) continue;
        if (mode == LOAD_USED && g_textureMemUsed + VRAM_MARGIN > VRAM_CAP) {
            g_texLeft++;
            continue;
        }
        double t0 = now_ms();
        u32 got = Texture_LoadFromMemory(&world->textures[i], g_resBufCur + offsets[i], 0u);
        if (i < TEX_MAX) g_texMs[i] = (f32)(now_ms() - t0);
        if (got == 0u)
            game_log_line("guest-scene: texture %d did not load", (int)i + 1);
        else if (i < TEX_MAX)
            loaded++, g_texLoaded[i] = 1, first = first < 0 ? i : first;
    }
    /* The loader's mesh resolver never returns from a texture record that was not loaded (2026-11-11: the game
     * thread hung there), so each record left out stands in as a copy of the first loaded one. Nothing the boss copy
     * draws uses those; only loaded records are freed (g_texLoaded). */
    for (s32 i = 0; mode == LOAD_USED && first >= 0 && i < world->texture_count; i++) {
        if (i < TEX_MAX && !g_texLoaded[i]) world->textures[i] = world->textures[first];
    }
    if (mode == LOAD_USED)
        game_log_line("guest-scene: textures: %d of %d loaded for the boss copy, %d left out for want of video memory", loaded,
                      (int)world->texture_count, g_texLeft);
    world->sound_samples = NULL;
    world->sound_defs = NULL;
    world->table_1d4 = Ghq_LoadTable(GHQ_TABLE_3, NULL);
    world->meshes = Ghq_LoadTable(GHQ_MESHES, (GhqFixupFn)Ghq_ResolveMesh);
    world->anims = Ghq_LoadTable(GHQ_ANIMS, Ghq_NoFixup);
    g_fxLo = g_resBufCur;
    world->effect_defs = Ghq_LoadTable(GHQ_EFFECTS, (GhqFixupFn)Ghq_ResolveEffect);
    g_fxHi = g_resBufCur;
    world->fonts = mode == LOAD_ALL ? Ghq_LoadTable(GHQ_FONTS, SpriteSet_Resolve) : NULL; /* a guest's fonts are not used */
    close_ghq();
    sh4_set_r(8, r8_entry);
    return 1u;
}

static u32 table_count(const void *table)
{
    return table != NULL ? ((const u32 *)table)[-1] : 0u;
}

static s32 word_at(const u8 *ext, u32 size, u32 off)
{
    return off + 4u <= size ? *(const s32 *)(ext + off) : -999;
}

/* What entity ent of the guest is made of, and the ids it uses. */
static void log_entity(s32 ent)
{
    static u8 ext[0x1000];
    const EntityDesc *d;
    u32 at = 0;
    s32 def, w[4];
    if (ent < 1 || ent > g_guest.entity_count) {
        game_log_line("guest-scene: entity %d not among its %d", (int)ent, (int)g_guest.entity_count);
        return;
    }
    d = g_guest.entity_descs[ent - 1];
    game_log_line("guest-scene: entity %d kind %d ext %u layers %d script var %d source %u", (int)ent, (int)d->kind,
                  (unsigned)d->ext_size, (int)d->layer_count, (int)d->script_var, (unsigned)d->script_source);
    for (s32 i = 0; i < d->layer_count; i++) {
        const EntityLayerDef *l = g_guest.layer_defs[d->layer_ids[i] - 1];
        game_log_line("guest-scene:   layer %d id %d kind %d data %u at ext %u vars %u", (int)i, (int)d->layer_ids[i],
                      (int)l->kind, (unsigned)l->data_size, (unsigned)at, (unsigned)l->vars_size);
        if (at + l->data_size <= sizeof ext) Mem_Copy(ext + at, (const u8 *)l + l->data_offset, l->data_size);
        at += l->data_size;
    }
    game_log_line("guest-scene:   meshes %d %d %d %d %d anim %d hud icon %d shadow %d unit def %d slot1 weapon %d",
                  (int)word_at(ext, at, 0x58), (int)word_at(ext, at, 0x5c), (int)word_at(ext, at, 0x60),
                  (int)word_at(ext, at, 0x64), (int)word_at(ext, at, 0x68), (int)word_at(ext, at, 0x74),
                  (int)word_at(ext, at, 0x11c), (int)word_at(ext, at, 0x130), (int)word_at(ext, at, 0x208),
                  (int)word_at(ext, at, 0x23c));
    for (int i = 0; i < 4; i++) w[i] = word_at(ext, at, 0x244u + 0x1cu * (u32)i);
    game_log_line("guest-scene:   weapons %d %d %d %d", (int)w[0], (int)w[1], (int)w[2], (int)w[3]);
    def = word_at(ext, at, 0x208);
    if (def >= 1 && def <= g_guest.unit_def_count) {
        const UnitDef *u = g_guest.unit_defs[def - 1];
        game_log_line("guest-scene:   unit def %d flags %08x beams %d guns %d launchers %d", (int)def, (unsigned)u->flags,
                      (int)u->beam_count, (int)u->gun_count, (int)u->launcher_count);
    }
    for (int i = 0; i < 4; i++) {
        if (w[i] >= 1 && w[i] <= g_guest.weapon_def_count) {
            const WeaponDef *wd = g_guest.weapon_defs[w[i] - 1];
            game_log_line("guest-scene:   weapon %d flags %08x mesh %d", (int)w[i], (unsigned)wd->flags,
                          (wd->flags & 0x2u) ? (int)wd->mesh[0] : 0);
        }
    }
}

static void merge(const char *scene, const s32 *ents, int n);
static void mark_used(s32 ent, int quiet);
static void survey(u32 vram0);
static void unmerge(void);

static void guest_load(const char *arg)
{
    char name[48], path[80];
    const char *comma = strchr(arg, ',');
    size_t n = comma != NULL ? (size_t)(comma - arg) : strlen(arg);
    GameWorld level;
    const DemoHeader *demo = g_demoData;
    s32 mode = g_gameMode;
    TextFont *font = g_activeFont;
    u8 *res_buf = g_resBuf, *res_cur = g_resBufCur, *res_end = g_resBufEnd, *vars;
    u32 vram0 = g_textureMemUsed, need, room = (u32)sizeof g_guestBuf, ok;
    if (n == 0 || n >= sizeof name) return;
    Mem_Copy(name, arg, n);
    name[n] = '\0';
    {   /* the scene folder, the name, the extension (no sprintf: its deprecation warning is an error here) */
        static const char k_pre[] = "\\SCENE\\", k_ext[] = ".GHQ";
        size_t at = sizeof k_pre - 1;
        Mem_Copy(path, k_pre, (u32)at);
        Mem_Copy(path + at, name, (u32)n);
        Mem_Copy(path + at + n, k_ext, (u32)sizeof k_ext);
    }
    need = guest_need(path);
    if (need == 0 || need + GUEST_VARS > room) {
        game_log_line("guest-scene: %s not loaded: needs %u, its buffer holds %u", path, (unsigned)need, (unsigned)room);
        return;
    }
    level = g_levelWorld;
    ok = 0u;
    /* In play only the textures in k_playTex are loaded; a test loads them all, and prints that list. */
    if (g_bossAuto) {
        memset(g_texUse, 0, sizeof g_texUse);
        for (u32 k = 0; k < sizeof k_playTex / sizeof k_playTex[0]; k++) {
            if (k_playTex[k] >= 1 && k_playTex[k] <= TEX_MAX) g_texUse[k_playTex[k] - 1] = 1;
        }
    }
    for (int pass = 1; pass < 2; pass++) {
        g_resBuf = g_resBufCur = g_guestBuf; /* the guest's own resource buffer while it loads */
        g_resBufEnd = g_guestBuf + sizeof g_guestBuf;
        vars = ResBuf_Alloc(GUEST_VARS);
        memset(&g_levelWorld, 0, sizeof g_levelWorld);
        g_levelWorld.mem.buffer_d8 = g_levelWorld.mem.buffer_d8_cur = vars;
        g_levelWorld.mem.buffer_d8_size = GUEST_VARS;
        g_world = &g_levelWorld;
        double t0 = now_ms();
        ok = guest_ghq_load(path, g_bossAuto ? LOAD_USED : LOAD_ALL);
        g_loadMs = (f32)(now_ms() - t0);
        g_guest = g_levelWorld;
        g_levelWorld = level;
        g_world = &g_levelWorld;
    }
    if (ok && !g_bossAuto && comma != NULL) mark_used((s32)atoi(comma + 1), 0);
    if (ok && g_bossAuto) { /* each boss: every texture it draws with is loaded */
        for (int k = 0; k < BOSSES; k++) {
            int miss = 0;
            mark_used(k_ladder[k], 1);
            for (int i = 0; i < TEX_MAX && i < g_guest.texture_count; i++) miss += g_texUse[i] && !g_texLoaded[i];
            g_bossTexOk[k] = miss == 0;
            if (miss) game_log_line("guest-scene: boss %d not offered: %d of its textures not loaded", (int)k_ladder[k], miss);
        }
    }
    if (ok && !g_bossAuto && host_arg("--guest-boss-survey") != NULL) survey(vram0);
    g_guestUsed = (u32)(g_resBufCur - g_guestBuf);
    g_resBuf = res_buf, g_resBufCur = res_cur, g_resBufEnd = res_end;
    g_demoData = demo;
    g_gameMode = mode;
    g_activeFont = font;
    if (!ok) {
        memset(&g_guest, 0, sizeof g_guest);
        game_log_line("guest-scene: %s did not open", path);
        return;
    }
    g_guestFor = level.mem.scene_data;
    game_log_line("guest-scene: %s loaded: its buffer %u used (measured %u at most at once) of %u; video memory %u, now %u; vars %u of %u",
                  path, (unsigned)g_guestUsed, (unsigned)need, (unsigned)sizeof g_guestBuf,
                  (unsigned)(g_textureMemUsed - vram0), (unsigned)g_textureMemUsed, (unsigned)g_guest.vars_size,
                  (unsigned)GUEST_VARS);
    game_log_line("guest-scene: entities %d layer defs %d scripts %d blobs %u unit defs %d weapon defs %d textures %d "
                  "sounds %d meshes %u anims %u effects %u sound defs %u fonts %u",
                  (int)g_guest.entity_count, (int)g_guest.layer_def_count, (int)g_guest.script_count,
                  (unsigned)g_guest.script_blob_count, (int)g_guest.unit_def_count, (int)g_guest.weapon_def_count,
                  (int)g_guest.texture_count, (int)g_guest.sound_count, (unsigned)table_count(g_guest.meshes),
                  (unsigned)table_count(g_guest.anims), (unsigned)table_count(g_guest.effect_defs),
                  (unsigned)table_count(g_guest.sound_defs), (unsigned)table_count(g_guest.fonts));
    if (g_bossAuto) {
        merge(name, k_ladder, BOSSES);
    } else if (comma != NULL) {
        s32 ent = (s32)atoi(comma + 1);
        log_entity(ent);
        merge(name, &ent, 1);
    }
    if (g_merged) heap_swap(1);
}

/* Called by Coop_SpawnEntities before an arena's entities spawn. */
void GuestScene_ArenaSpawning(void)
{
    static int s_arg = -1;
    static const char *s_name;
    if (s_arg < 0) {
        s_name = host_arg("--guest-scene");
        s_arg = s_name != NULL;
    }
    for (int k = 0; k < BOSSES; k++) g_bossIds[k] = 0;
    g_bossSpawnN = 0;
    if (g_world != &g_levelWorld || g_sceneIsGroup9 == 0) return;
    if (!s_arg && !BattleAi_BossCopyWanted()) return;
    g_bossAuto = !s_arg;
    if (g_guestFor != NULL && g_guestFor == g_levelWorld.mem.scene_data) return; /* a restart: still loaded */
    guest_load(s_arg ? s_name : PLAY_GUEST);
}

/* Wraps Ghq_FreeScene (8c041c08): the guest's textures and sound bank go before the arena's. */
void GuestScene_FreeScene(void)
{
    g_pinned = NULL; /* test pin: not past its scene */
    if (g_guestFor != NULL && g_world == &g_levelWorld && g_levelWorld.mem.scene_data == g_guestFor) {
        u32 vram0 = g_textureMemUsed;
        unmerge(); /* the arena's own tables, before it is freed */
        heap_swap(0); /* the arena's own scratch heap */
        Pvr_WaitRenderDone();
        for (s32 i = 0; g_guest.textures != NULL && i < g_guest.texture_count; i++) {
            if (i >= TEX_MAX || !g_texLoaded[i]) { /* never loaded: nothing of its own to free */
                Mem_Zero(&g_guest.textures[i], SPRITE_TEXTURE_SIZE);
                continue;
            }
            if (g_renderMode == RENDER_MODE_PVR) Texture_FreeSurface(&g_guest.textures[i]);
            Mem_Zero(&g_guest.textures[i], SPRITE_TEXTURE_SIZE);
        }
        if (g_guest.sound_samples != NULL) SoundBank_Free((SoundBank *)((u8 *)g_guest.sound_samples - 4));
        game_log_line("guest-scene: unloaded, video memory freed %u", (unsigned)(vram0 - g_textureMemUsed));
        memset(&g_guest, 0, sizeof g_guest);
        g_guestFor = NULL;
    }
    Ghq_FreeScene();
}

/* --entity-dump N (tests): entity N of the scene running, its kind data and its variables as the nonzero words, once
 * on the first game tick of the scene and again 120 ticks later: the values its start scripts set, which its layer
 * templates hold as 0 (a guest entity's mesh and unit definition among them). Called on every game tick
 * (BattleAi_StepPhysics); without the option it returns at once. */
/* line[at..]: sep, then v in hex; returns the new end (the line stays 0-terminated). */
static int put_hex(char *line, int at, char sep, u32 v)
{
    char digits[8];
    int n = 0;
    line[at++] = sep;
    do digits[n++] = "0123456789abcdef"[v & 15u], v >>= 4; while (v != 0u);
    while (n > 0) line[at++] = digits[--n];
    line[at] = '\0';
    return at;
}

static void dump_words(const char *what, s32 id, const u8 *base, u32 size)
{
    char line[400] = "";
    int len = 0, n = 0;
    for (u32 off = 0; off + 4u <= size; off += 4u) {
        u32 v = *(const u32 *)(base + off);
        if (v == 0u) continue;
        len = put_hex(line, put_hex(line, len, ' ', off), ':', v); /* no sprintf: its deprecation warning is an error */
        if (++n == 12) {
            game_log_line("entity-dump: %d %s%s", (int)id, what, line);
            len = n = 0;
        }
    }
    if (n > 0) game_log_line("entity-dump: %d %s%s", (int)id, what, line);
}

static void place_boss(void);
static s32 strongest_unit(void);
static s32 g_bossPending;

void GuestScene_DumpTick(void)
{
    static int s_id = -1, s_ticks;
    static const void *s_scene;
    Entity *e;
    if ((g_frameCount & 63u) == 0u) heap_check();
    if (g_bossPending > 0) place_boss();
    if (g_pinned != NULL && g_world == &g_levelWorld && g_pinned->body != NULL) { /* test: the close-up holds still */
        g_pinned->body->xform = g_pinXf;
        g_pinned->body->rest_pos = g_pinXf.pos;
        g_pinned->event_flags |= ENTITY_EVENT_XFORM_SET;
    }
    { /* test: --move-entity N puts entity N of a mission in front of player 1, 30 ticks into the scene */
        static const char *s_mv = (const char *)1;
        static const void *s_mvScene;
        static s32 s_mvTicks;
        if (s_mv == (const char *)1) s_mv = host_arg("--move-entity");
        if (s_mv != NULL && g_world == &g_levelWorld) {
            if (s_mvScene != g_levelWorld.mem.scene_data) s_mvScene = g_levelWorld.mem.scene_data, s_mvTicks = 0;
            if (++s_mvTicks == 30) g_bossPending = strcmp(s_mv, "max") == 0 ? strongest_unit() : (s32)atoi(s_mv);
        }
    }
    if (s_id < 0) {
        const char *v = host_arg("--entity-dump");
        s_id = v != NULL ? (int)atoi(v) : 0;
    }
    if (s_id <= 0 || g_world != &g_levelWorld || s_id > g_levelWorld.entity_count || g_levelWorld.entities == NULL) return;
    if (s_scene != g_levelWorld.mem.scene_data) s_scene = g_levelWorld.mem.scene_data, s_ticks = 0;
    if ((s_ticks == 0 || s_ticks == 120) && (e = g_levelWorld.entities[s_id - 1]) != NULL && e->desc != NULL) {
        const EntityDesc *d = e->desc;
        u32 vars = 0;
        for (s32 i = 0; i < d->layer_count; i++) vars += g_levelWorld.layer_defs[d->layer_ids[i] - 1]->vars_size;
        game_log_line("entity-dump: %d tick %d kind %d ext %u vars %u", s_id, s_ticks, (int)d->kind, (unsigned)d->ext_size,
                      (unsigned)vars);
        if (e->body != NULL)
            game_log_line("entity-dump: %d body at %d %d %d, state %08x", s_id, (int)e->body->xform.pos.x,
                          (int)e->body->xform.pos.y, (int)e->body->xform.pos.z, (unsigned)e->state_flags);
        dump_words("ext", s_id, (const u8 *)e->ext.base, d->ext_size);
        if (e->vars != NULL) dump_words("vars", s_id, (const u8 *)e->vars, vars);
    }
    s_ticks++;
}

/* ---- The boss copy: entity ENT of the guest spawned in the arena (--guest-scene NAME,ENT) ----
 *
 * Once the guest is loaded, its tables are joined to the arena's: the arena's world gets new id tables (meshes,
 * anims, effects, unit, weapon and layer definitions) holding the arena's entries, then the guest's. A guest id is
 * its own id plus the arena's count. Textures stay in their own tables: Texture_Get (8c040e98, wrapped by
 * GuestScene_TextureGet) gives guest ids, the arena's texture count + 1 and above, from the guest's table. A
 * guest's meshes and effects need nothing: the loader bound their textures, materials and meshes to pointers.
 *
 * The guest's unit and weapon definitions have their ids renumbered in place (each word once: definitions can share
 * blocks). Their sound ids are put onto the arena's sounds, since the guest's sound bank is not loaded: a guest
 * unit makes arena sounds for now. The ids in its animations' events are not known yet and are not renumbered.
 *
 * The entity: its layer definitions are copied with their start scripts replaced by an empty one (Yield), and
 * the values those scripts and the description's script set are written into the copies' kind data first (the
 * scripts address the guest's own entity numbers, which mean something else in an arena). Only entities whose
 * start values are known are copied (k_starts). Its variables keep their templates: the values the scripts give
 * them are for the boss's own mission threads, which do not run. The copied description runs no script.
 *
 * Coop_SpawnEntities appends the description to the arena's spawn list (GuestScene_BossDesc) and, once spawned,
 * GuestScene_BossSpawned places it in front of player 1's unit. GuestScene_FreeScene puts the arena's tables back
 * before the arena is freed. */

#define MERGE_CAP 2048
#define BOSS_BUF 0x40000u
#define PATCHED_MAX 4096
#define WEAPON_LEVELS 3

typedef struct Merged { void *slot[MERGE_CAP + 1]; } Merged; /* slot[0]: the count word a table keeps before id 1 */
static Merged g_mMeshes, g_mAnims, g_mEffects, g_mUnits, g_mWeapons, g_mLayers;
static struct { s32 meshes, anims, effects, units, weapons, layers, sounds; } g_base; /* the arena's counts */
static struct {
    Mesh **meshes;
    void **anims;
    const struct EffectDef **effects;
    struct UnitDef **units;
    struct WeaponDef **weapons;
    const struct EntityLayerDef **layers;
    s32 unit_count, weapon_count, layer_count;
} g_saved;
static int g_merged;
static u32 g_texBase, g_texCount; /* Texture_Get: ids g_texBase + 1 .. g_texBase + g_texCount are the guest's */
static u8 g_bossBuf[BOSS_BUF];    /* the copied layer definitions and descriptions */
static u32 g_bossUsed;            /* of it */
static const EntityDesc *g_bossDescs[BOSSES]; /* [rung] (or [0]: the test's one); NULL: not copied */
static const void *g_patched[PATCHED_MAX];
static int g_patchedCount;

/* The values an entity's start scripts set in its kind data (byte offsets over all its layers), from the scene's
 * disassembled scripts (.work\bots16\scenes\aire08boss_scripts.txt): the layer scripts in layer order, then the
 * description's, without the position. */
typedef struct StartValue { u16 off; u16 is_float; s32 i; f32 f; } StartValue;
/* Generated by .work\tc-user-fixes\bosses\gen_starts.py from the disassembled scripts: 112 Huggy Bear's plane;
 * 117..124 (not 119, a prop) the seven room bosses as the final duel's player units (team 1, a controller slot each);
 * 125..131 the same seven as the duel's other set (ammo 50, no team or slot). */
static const StartValue k_aire08Boss112[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {264, 0, 0, 0}, {636, 0, 7, 0}, {364, 0, 3000, 0}, {368, 0, 4000, 0}, {520, 0, 1, 0}, {332, 0, 0, 0}, {16, 0, 49151, 0}, {88, 0, 126, 0}, {168, 1, 0, 0.5f}, {252, 0, 100000, 0}, {520, 0, 1, 0}, {324, 0, 0, 0}, {608, 0, 18, 0}, {724, 1, 0, 3.0f}, {732, 1, 0, 0.0f}, {736, 1, 0, 0.8f},
};
static const StartValue k_aire08Boss117[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {168, 1, 0, 2.0f}, {264, 0, 0, 0}, {196, 1, 0, 1000.0f}, {716, 1, 0, 0.01f}, {720, 1, 0, 0.025f}, {724, 1, 0, 0.03f}, {636, 0, 8, 0}, {716, 1, 0, 0.7f}, {720, 1, 0, 1.1f}, {724, 1, 0, 1.5f}, {88, 0, 31, 0}, {252, 0, 50000, 0}, {304, 0, 32, 0}, {520, 0, 2, 0}, {608, 0, 9, 0}, {292, 0, 1, 0}, {296, 0, 0, 0}, {616, 0, 99, 0},
};
static const StartValue k_aire08Boss118[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {168, 1, 0, 2.0f}, {264, 0, 0, 0}, {196, 1, 0, 1000.0f}, {716, 1, 0, 0.01f}, {720, 1, 0, 0.025f}, {724, 1, 0, 0.03f}, {636, 0, 8, 0}, {716, 1, 0, 0.7f}, {720, 1, 0, 1.1f}, {724, 1, 0, 1.5f}, {88, 0, 34, 0}, {252, 0, 50000, 0}, {304, 0, 35, 0}, {520, 0, 3, 0}, {608, 0, 10, 0}, {292, 0, 1, 0}, {296, 0, 0, 0}, {324, 0, 2, 0}, {332, 0, 0, 0}, {616, 0, 99, 0},
};
static const StartValue k_aire08Boss120[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {168, 1, 0, 2.0f}, {264, 0, 0, 0}, {196, 1, 0, 1000.0f}, {716, 1, 0, 0.01f}, {720, 1, 0, 0.025f}, {724, 1, 0, 0.03f}, {636, 0, 8, 0}, {716, 1, 0, 0.7f}, {720, 1, 0, 1.1f}, {724, 1, 0, 1.5f}, {88, 0, 38, 0}, {252, 0, 50000, 0}, {304, 0, 39, 0}, {520, 0, 4, 0}, {608, 0, 11, 0}, {292, 0, 1, 0}, {296, 0, 0, 0}, {324, 0, 3, 0}, {332, 0, 0, 0}, {616, 0, 99, 0},
};
static const StartValue k_aire08Boss121[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {264, 0, 0, 0}, {636, 0, 7, 0}, {364, 0, 3000, 0}, {368, 0, 4000, 0}, {252, 0, 50000, 0}, {196, 1, 0, 1000.0f}, {740, 1, 0, 1.6f}, {732, 1, 0, 0.4f}, {736, 1, 0, 1.2f}, {88, 0, 41, 0}, {304, 0, 42, 0}, {520, 0, 5, 0}, {608, 0, 12, 0}, {292, 0, 1, 0}, {296, 0, 0, 0}, {324, 0, 4, 0}, {332, 0, 0, 0}, {616, 0, 99, 0},
};
static const StartValue k_aire08Boss122[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {168, 1, 0, 2.0f}, {264, 0, 0, 0}, {196, 1, 0, 1000.0f}, {716, 1, 0, 0.01f}, {720, 1, 0, 0.025f}, {724, 1, 0, 0.03f}, {636, 0, 8, 0}, {716, 1, 0, 0.7f}, {720, 1, 0, 1.1f}, {724, 1, 0, 1.5f}, {88, 0, 44, 0}, {252, 0, 50000, 0}, {304, 0, 45, 0}, {520, 0, 6, 0}, {608, 0, 13, 0}, {292, 0, 1, 0}, {296, 0, 0, 0}, {324, 0, 5, 0}, {332, 0, 0, 0}, {616, 0, 99, 0},
};
static const StartValue k_aire08Boss123[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {164, 1, 0, 0.01f}, {168, 1, 0, 2.0f}, {264, 0, 0, 0}, {636, 0, 7, 0}, {368, 0, 1200, 0}, {196, 1, 0, 1000.0f}, {88, 0, 48, 0}, {116, 0, 12, 0}, {252, 0, 50000, 0}, {304, 0, 49, 0}, {520, 0, 7, 0}, {608, 0, 14, 0}, {744, 1, 0, 2.5f}, {748, 1, 0, 0.8f}, {756, 1, 0, 1.2f}, {752, 1, 0, 0.7f}, {760, 1, 0, 1.6f}, {292, 0, 1, 0}, {296, 0, 0, 0}, {324, 0, 6, 0}, {332, 0, 0, 0}, {616, 0, 99, 0},
};
static const StartValue k_aire08Boss124[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {264, 0, 0, 0}, {636, 0, 7, 0}, {364, 0, 3000, 0}, {368, 0, 4000, 0}, {252, 0, 50000, 0}, {196, 1, 0, 1000.0f}, {740, 1, 0, 1.6f}, {732, 1, 0, 0.4f}, {736, 1, 0, 1.2f}, {88, 0, 51, 0}, {116, 0, 13, 0}, {520, 0, 8, 0}, {608, 0, 15, 0}, {292, 0, 1, 0}, {296, 0, 0, 0}, {304, 0, 142, 0}, {324, 0, 7, 0}, {332, 0, 0, 0}, {616, 0, 99, 0},
};
static const StartValue k_aire08Boss125[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {168, 1, 0, 2.0f}, {264, 0, 0, 0}, {196, 1, 0, 1000.0f}, {716, 1, 0, 0.01f}, {720, 1, 0, 0.025f}, {724, 1, 0, 0.03f}, {636, 0, 8, 0}, {716, 1, 0, 0.7f}, {720, 1, 0, 1.1f}, {724, 1, 0, 1.5f}, {88, 0, 1073741892, 0}, {252, 0, 50000, 0}, {196, 1, 0, 200.0f}, {300, 0, 0, 0}, {324, 0, 0, 0}, {332, 0, 0, 0}, {16, 0, 16384, 0}, {88, 0, 31, 0}, {196, 1, 0, 300.0f}, {304, 0, 32, 0}, {520, 0, 2, 0}, {616, 0, 50, 0},
};
static const StartValue k_aire08Boss126[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {168, 1, 0, 2.0f}, {264, 0, 0, 0}, {196, 1, 0, 1000.0f}, {716, 1, 0, 0.01f}, {720, 1, 0, 0.025f}, {724, 1, 0, 0.03f}, {636, 0, 8, 0}, {716, 1, 0, 0.7f}, {720, 1, 0, 1.1f}, {724, 1, 0, 1.5f}, {88, 0, 1073741892, 0}, {252, 0, 50000, 0}, {196, 1, 0, 200.0f}, {300, 0, 0, 0}, {324, 0, 0, 0}, {332, 0, 0, 0}, {16, 0, 32768, 0}, {88, 0, 34, 0}, {196, 1, 0, 300.0f}, {304, 0, 35, 0}, {520, 0, 3, 0}, {608, 0, 10, 0}, {616, 0, 50, 0},
};
static const StartValue k_aire08Boss127[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {168, 1, 0, 2.0f}, {264, 0, 0, 0}, {196, 1, 0, 1000.0f}, {716, 1, 0, 0.01f}, {720, 1, 0, 0.025f}, {724, 1, 0, 0.03f}, {636, 0, 8, 0}, {716, 1, 0, 0.7f}, {720, 1, 0, 1.1f}, {724, 1, 0, 1.5f}, {88, 0, 1073741892, 0}, {252, 0, 50000, 0}, {196, 1, 0, 200.0f}, {300, 0, 0, 0}, {324, 0, 0, 0}, {332, 0, 0, 0}, {16, 0, 48896, 0}, {88, 0, 38, 0}, {196, 1, 0, 300.0f}, {304, 0, 39, 0}, {520, 0, 4, 0}, {616, 0, 50, 0},
};
static const StartValue k_aire08Boss128[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {264, 0, 0, 0}, {636, 0, 7, 0}, {364, 0, 3000, 0}, {368, 0, 4000, 0}, {252, 0, 50000, 0}, {196, 1, 0, 1000.0f}, {740, 1, 0, 1.6f}, {732, 1, 0, 0.4f}, {736, 1, 0, 1.2f}, {88, 0, 1073741892, 0}, {196, 1, 0, 200.0f}, {296, 0, 3, 0}, {300, 0, 0, 0}, {324, 0, 0, 0}, {332, 0, 0, 0}, {16, 0, 5375, 0}, {88, 0, 41, 0}, {304, 0, 42, 0}, {520, 0, 5, 0}, {608, 0, 12, 0},
};
static const StartValue k_aire08Boss129[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {168, 1, 0, 2.0f}, {264, 0, 0, 0}, {196, 1, 0, 1000.0f}, {716, 1, 0, 0.01f}, {720, 1, 0, 0.025f}, {724, 1, 0, 0.03f}, {636, 0, 8, 0}, {716, 1, 0, 0.7f}, {720, 1, 0, 1.1f}, {724, 1, 0, 1.5f}, {88, 0, 1073741892, 0}, {252, 0, 50000, 0}, {196, 1, 0, 200.0f}, {300, 0, 0, 0}, {324, 0, 0, 0}, {332, 0, 0, 0}, {16, 0, 32768, 0}, {88, 0, 44, 0}, {196, 1, 0, 300.0f}, {304, 0, 45, 0}, {520, 0, 6, 0}, {616, 0, 50, 0},
};
static const StartValue k_aire08Boss130[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {264, 0, 0, 0}, {636, 0, 7, 0}, {364, 0, 3000, 0}, {368, 0, 4000, 0}, {252, 0, 50000, 0}, {196, 1, 0, 1000.0f}, {740, 1, 0, 1.6f}, {732, 1, 0, 0.4f}, {736, 1, 0, 1.2f}, {88, 0, 1073741892, 0}, {196, 1, 0, 200.0f}, {296, 0, 3, 0}, {300, 0, 0, 0}, {324, 0, 0, 0}, {332, 0, 0, 0}, {12, 0, 64895, 0}, {16, 0, 32767, 0}, {88, 0, 48, 0}, {304, 0, 49, 0}, {520, 0, 7, 0}, {608, 0, 14, 0},
};
static const StartValue k_aire08Boss131[] = {
    {24, 0, 28, 0}, {108, 0, 1, 0}, {168, 1, 0, 1.9f}, {296, 0, 1, 0}, {140, 0, 0, 0}, {264, 0, 0, 0}, {636, 0, 7, 0}, {364, 0, 3000, 0}, {368, 0, 4000, 0}, {252, 0, 50000, 0}, {196, 1, 0, 1000.0f}, {740, 1, 0, 1.6f}, {732, 1, 0, 0.4f}, {736, 1, 0, 1.2f}, {88, 0, 1073741892, 0}, {196, 1, 0, 200.0f}, {296, 0, 3, 0}, {300, 0, 0, 0}, {324, 0, 0, 0}, {332, 0, 0, 0}, {16, 0, 16383, 0}, {88, 0, 51, 0}, {304, 0, 142, 0}, {520, 0, 8, 0}, {608, 0, 15, 0},
};
typedef struct StartValues { const char *scene; s32 ent; const StartValue *v; u32 n; } StartValues;
#define SV(e) {"aire08Boss", e, k_aire08Boss##e, sizeof k_aire08Boss##e / sizeof k_aire08Boss##e[0]}
static const StartValues k_starts[] = {
    SV(112), SV(117), SV(118), SV(120), SV(121), SV(122), SV(123), SV(124), SV(125), SV(126), SV(127), SV(128), SV(129), SV(130), SV(131),
};
#undef SV

/* The start values of entity ent of scene, or NULL. */
static const StartValues *find_starts(const char *scene, s32 ent)
{
    for (u32 k = 0; k < sizeof k_starts / sizeof k_starts[0]; k++) {
        const char *a = k_starts[k].scene, *b = scene;
        while (*a != '\0' && (*a | 0x20) == (*b | 0x20)) a++, b++;
        if (*a == '\0' && *b == '\0' && k_starts[k].ent == ent) return &k_starts[k];
    }
    return NULL;
}

static int once(const void *p)
{
    for (int i = 0; i < g_patchedCount; i++) {
        if (g_patched[i] == p) return 0;
    }
    if (g_patchedCount == PATCHED_MAX) return 0;
    g_patched[g_patchedCount++] = p;
    return 1;
}

/* A guest id word onto the joined table; none (<= 0) and shared or system ids stay. */
static void renum(void *word, s32 base)
{
    s32 *p = (s32 *)word;
    if (p == NULL || *p <= 0 || (*p & 0x60000000) != 0 || !once(p)) return;
    *p += base;
}

/* A guest sound id onto one of the arena's sounds. */
static void resound(void *word)
{
    s32 *p = (s32 *)word;
    if (p == NULL || *p <= 0 || (*p & 0x60000000) != 0 || g_base.sounds <= 0 || !once(p)) return;
    *p = (*p - 1) % g_base.sounds + 1;
}

/* A relocated pointer field: an offset of 0 became the definition itself, which means none. */
static void *field(const void *def, const void *p)
{
    return p != NULL && p != def ? (void *)p : NULL;
}

/* A per-level array (weapon level 1..3): the id word at word first of each stride-word entry. */
static void levels(const void *def, const void *arr, int first, int stride, s32 base, int sound)
{
    s32 *p = (s32 *)field(def, arr);
    if (p == NULL) return;
    for (int l = 0; l < WEAPON_LEVELS; l++) {
        if (sound) resound(p + l * stride + first);
        else renum(p + l * stride + first, base);
    }
}

static void renum_weapon(WeaponDef *w)
{
    u32 f = w->flags;
    if (f & 0x2u) levels(w, w->mesh, 0, 1, g_base.meshes, 0);
    if (f & 0x4u) levels(w, w->launch_fx, 0, 1, g_base.effects, 0);
    if (f & 0x8u) levels(w, w->trail, 0, 3, g_base.effects, 0);
    if (f & 0x10u) levels(w, w->impact_fx, 0, 1, g_base.effects, 0);
    if (f & 0x100000u) levels(w, w->expire_fx, 0, 1, g_base.effects, 0);
    if (f & 0x200000u) levels(w, w->beam, 2, 3, g_base.effects, 0);
    if (f & 0x4000u) levels(w, w->icons, 0, 1, (s32)g_texBase, 0);
    if (f & 0x8000u) levels(w, w->icons_alt, 0, 1, (s32)g_texBase, 0);
    if (f & 0x20000u) levels(w, w->aim_icons, 0, 1, (s32)g_texBase, 0);
    if (f & 0x80u) levels(w, w->launch_sound, 0, 1, 0, 1);
    if (f & 0x100u) levels(w, w->loop_sound, 0, 1, 0, 1);
    if (f & 0x200u) levels(w, w->impact_sound, 0, 1, 0, 1);
    if (f & 0x40000u) levels(w, w->hit_sound, 0, 1, 0, 1);
    if (f & 0x80000u) levels(w, w->expire_sound, 0, 1, 0, 1);
    if (w->zone_fx_count > 0 && field(w, w->zone_fx) != NULL) {
        WeaponZoneFx *z = (WeaponZoneFx *)w->zone_fx;
        for (s32 i = 0; i < w->zone_fx_count; i++) {
            for (int l = 0; l < WEAPON_LEVELS; l++) {
                renum(&z[i].levels[l].effect, g_base.effects);
                resound(&z[i].levels[l].sound);
            }
        }
    }
}

static void renum_unit(UnitDef *u)
{
    u32 f = u->flags;
    if (f & 0x2u) renum(field(u, u->static_pose), g_base.anims);
    if (f & 0x20000u) renum(field(u, (const void *)(uintptr_t)u->unknown_90), g_base.anims);
    if (u->beam_count > 0 && field(u, u->beams) != NULL) {
        UnitBeam *b = (UnitBeam *)u->beams;
        for (s32 i = 0; i < u->beam_count; i++) {
            for (int k = 0; k < UNIT_BEAM_EFFECTS; k++) renum(&b[i].effects[k], g_base.effects);
        }
    }
    if ((f & 0x10000u) && field(u, u->engine) != NULL) {
        UnitEngineFx *e = (UnitEngineFx *)u->engine;
        renum(&e->effect, g_base.effects);
        resound(&e->sound);
    }
    if (f & 0x4u) resound(field(u, u->motor_sound));
    if (f & 0x8u) resound(field(u, u->action_sound));
    if (f & 0x10u) resound(field(u, u->turn_sound));
    if (!(f & 0x1u) && field(u, u->slot_icons) != NULL) {
        HudSlotIcons *s = u->slot_icons;
        renum(&s->frame_tex, (s32)g_texBase);
        renum(&s->frame_selected_tex, (s32)g_texBase);
        resound(&s->load_sound);
        resound(&s->unload_sound);
        resound(&s->fail_sound);
    }
    if ((f & 0x2000u) && field(u, u->meters) != NULL) {
        for (int k = 0; k < 5; k++) renum((s32 *)u->meters + k, (s32)g_texBase);
    }
    if ((f & 0x4000u) && field(u, u->meters_alt) != NULL) {
        for (int k = 0; k < 5; k++) renum((s32 *)u->meters_alt + k, (s32)g_texBase);
    }
    if (f & 0x1000u) renum(field(u, u->ptr_7c), (s32)g_texBase);
}

/* ---- In play: the guest textures the boss copy needs (after a tables-only load, before any id is renumbered) ---- */

static void use_tex_ptr(const GameWorld *w, uintptr_t a)
{
    uintptr_t lo = (uintptr_t)w->textures;
    u32 i;
    if (w->textures == NULL || a < lo || (a - lo) % SPRITE_TEXTURE_SIZE != 0u) return;
    i = (u32)((a - lo) / SPRITE_TEXTURE_SIZE);
    if (i < (u32)w->texture_count && i < TEX_MAX) g_texUse[i] = 1;
}

static void use_tex_id(const GameWorld *w, s32 id)
{
    if (id >= 1 && id <= w->texture_count && id <= TEX_MAX) g_texUse[id - 1] = 1;
}

static void use_mesh(const GameWorld *w, Mesh *m)
{
    LibMeshPartIter it;
    for (void *g = m != NULL ? Lib_MeshPartIterBegin(&it, m) : NULL; g != NULL; g = Lib_MeshPartIterNext(&it))
        use_tex_ptr(w, (uintptr_t)((void *const *)g)[1]);
}

static void use_mesh_id(const GameWorld *w, s32 id)
{
    if (id >= 1 && (u32)id <= table_count(w->meshes)) use_mesh(w, w->meshes[id - 1]);
}

/* A weapon's per-level ids (levels()): meshes, or textures. */
static void use_levels(const GameWorld *w, const void *def, const void *arr, int mesh)
{
    const s32 *p = (const s32 *)field(def, arr);
    for (int l = 0; p != NULL && l < WEAPON_LEVELS; l++) {
        if (mesh) use_mesh_id(w, p[l]);
        else use_tex_id(w, p[l]);
    }
}

/* Marks in g_texUse what guest entity ent draws with: its meshes (the ids in its kind data once its start values
 * are in), its HUD icon, its unit definition's and weapons' textures and the weapons' meshes, and every texture and
 * mesh an effect definition points at (its weapons' and engine's effects, and whatever those start). */
/* Entity ent's kind data with its start values in (ext, its size); 0: no such entity. */
static u32 boss_ext(s32 ent, u8 *ext, u32 cap)
{
    const GameWorld *w = &g_guest;
    const StartValues *sv = find_starts("aire08Boss", ent);
    const EntityDesc *d;
    u32 at = 0;
    if (ent < 1 || ent > w->entity_count) return 0;
    d = w->entity_descs[ent - 1];
    for (s32 i = 0; i < d->layer_count; i++) {
        const EntityLayerDef *l = w->layer_defs[d->layer_ids[i] - 1];
        if (at + l->data_size <= cap) Mem_Copy(ext + at, (const u8 *)l + l->data_offset, l->data_size);
        at += l->data_size;
    }
    if (at > cap) at = cap;
    for (u32 k = 0; sv != NULL && k < sv->n; k++) {
        if ((u32)sv->v[k].off + 4u > at) continue;
        if (sv->v[k].is_float) *(f32 *)(ext + sv->v[k].off) = sv->v[k].f;
        else *(s32 *)(ext + sv->v[k].off) = sv->v[k].i;
    }
    return at;
}

static void mark_used(s32 ent, int quiet)
{
    static u8 ext[0x1000];
    static const u16 k_meshes[] = {0x58, 0x5c, 0x60, 0x64, 0x68, 0x130};
    const GameWorld *w = &g_guest;
    u32 at, nm = table_count(w->meshes);
    s32 def, wid[5];
    int n = 0;
    memset(g_texUse, 0, sizeof g_texUse);
    memset(ext, 0, sizeof ext);
    at = boss_ext(ent, ext, sizeof ext);
    for (u32 k = 0; k < 6; k++) use_mesh_id(w, word_at(ext, at, k_meshes[k]));
    use_tex_id(w, word_at(ext, at, 0x11c));
    def = word_at(ext, at, 0x208);
    if (def >= 1 && def <= w->unit_def_count) {
        const UnitDef *u = w->unit_defs[def - 1];
        u32 f = u->flags;
        if (!(f & 0x1u) && field(u, u->slot_icons) != NULL) {
            use_tex_id(w, (s32)u->slot_icons->frame_tex);
            use_tex_id(w, (s32)u->slot_icons->frame_selected_tex);
        }
        if ((f & 0x2000u) && field(u, u->meters) != NULL) {
            for (int k = 0; k < 5; k++) use_tex_id(w, ((const s32 *)u->meters)[k]);
        }
        if ((f & 0x4000u) && field(u, u->meters_alt) != NULL) {
            for (int k = 0; k < 5; k++) use_tex_id(w, ((const s32 *)u->meters_alt)[k]);
        }
        if ((f & 0x1000u) && field(u, u->ptr_7c) != NULL) use_tex_id(w, *(const s32 *)field(u, u->ptr_7c));
    }
    wid[0] = word_at(ext, at, 0x23c);
    for (u32 i = 0; i < 4; i++) wid[1 + i] = word_at(ext, at, 0x244u + 0x1cu * i);
    for (int i = 0; i < 5; i++) {
        const WeaponDef *wd;
        u32 f;
        if (wid[i] < 1 || wid[i] > w->weapon_def_count) continue;
        wd = w->weapon_defs[wid[i] - 1];
        f = wd->flags;
        if (f & 0x2u) use_levels(w, wd, wd->mesh, 1);
        if (f & 0x4000u) use_levels(w, wd, wd->icons, 0);
        if (f & 0x8000u) use_levels(w, wd, wd->icons_alt, 0);
        if (f & 0x20000u) use_levels(w, wd, wd->aim_icons, 0);
    }
    for (const u8 *p = (const u8 *)(((uintptr_t)g_fxLo + 3u) & ~(uintptr_t)3u); g_fxLo != NULL && p + 4 <= g_fxHi; p += 4) {
        uintptr_t v = *(const u32 *)p;
        if (v < (uintptr_t)g_guestBuf || v >= (uintptr_t)(g_guestBuf + sizeof g_guestBuf)) continue;
        use_tex_ptr(w, v);
        for (u32 m = 0; m < nm; m++) {
            if ((uintptr_t)w->meshes[m] == v) {
                use_mesh(w, w->meshes[m]);
                break;
            }
        }
    }
    for (int i = 0; i < TEX_MAX; i++) n += g_texUse[i];
    if (quiet) return;
    game_log_line("guest-scene: the boss copy needs %d of the guest's %d textures (effects table %u bytes)", n,
                  (int)w->texture_count, (unsigned)(g_fxHi - g_fxLo));
    for (int i = 0; i < TEX_MAX;) { /* the list for k_playTex, 24 ids a line */
        char line[200];
        int len = 0, k = 0;
        for (; i < TEX_MAX && k < 24; i++) {
            if (g_texUse[i]) len += snprintf(line + len, sizeof line - (size_t)len, "%d,", i + 1), k++;
        }
        if (k > 0) game_log_line("guest-scene: needs ids %s", line);
    }
}

/* --guest-boss-survey (tests, with a full --guest-scene aire08Boss,ENT load): each boss unit's kind, health, unit
 * definition, weapons and fuel from its kind data (start values in), the textures it draws with (mark_used): count,
 * video memory and load time, also beyond what the effects alone need; and all eight bosses' union against the
 * arena's own video memory (vram0) and the kit's cap. */
static void survey(u32 vram0)
{
    static const s32 k_ents[] = {112, 117, 118, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131};
    static u8 fx[TEX_MAX], uni[TEX_MAX], ext[0x1000];
    u32 fx_bytes = 0, uni_bytes = 0;
    f32 fx_ms = 0.0f, uni_ms = 0.0f;
    int fx_n = 0, uni_n = 0;
    mark_used(0, 1);
    memcpy(fx, g_texUse, sizeof fx);
    memset(uni, 0, sizeof uni);
    for (int i = 0; i < TEX_MAX && i < g_guest.texture_count; i++) {
        if (fx[i]) fx_n++, fx_bytes += g_guest.textures[i].mem_size, fx_ms += g_texMs[i];
    }
    game_log_line("guest-scene: survey: arena alone %u bytes of video memory, cap %u; the effects' textures %d, %u bytes, "
                  "%d.%03d ms; texture entry read %d.%03d ms; whole guest load %d ms", (unsigned)vram0, (unsigned)VRAM_CAP,
                  fx_n, (unsigned)fx_bytes, (int)fx_ms, (int)(fx_ms * 1000.0f) % 1000, (int)g_readMs,
                  (int)(g_readMs * 1000.0f) % 1000, (int)g_loadMs);
    for (u32 k = 0; k < sizeof k_ents / sizeof k_ents[0]; k++) {
        s32 e = k_ents[k];
        u32 at, bytes = 0, own_bytes = 0;
        f32 ms = 0.0f, own_ms = 0.0f;
        int n = 0, own = 0;
        const EntityDesc *d = e <= g_guest.entity_count ? g_guest.entity_descs[e - 1] : NULL;
        memset(ext, 0, sizeof ext);
        at = boss_ext(e, ext, sizeof ext);
        mark_used(e, 1);
        for (int i = 0; i < TEX_MAX && i < g_guest.texture_count; i++) {
            if (!g_texUse[i]) continue;
            n++, bytes += g_guest.textures[i].mem_size, ms += g_texMs[i];
            if (!fx[i]) own++, own_bytes += g_guest.textures[i].mem_size, own_ms += g_texMs[i];
            if (e <= 124) uni[i] = 1;
        }
        game_log_line("guest-scene: survey ent %d kind %d max_health %d fuel_max %d fuel %d team %d meter %d def %d mesh %d "
                      "slot1-locked weapon %d", (int)e, d != NULL ? (int)d->kind : -1, (int)word_at(ext, at, 0xfc),
                      (int)word_at(ext, at, 0x220), (int)word_at(ext, at, 0x224), (int)word_at(ext, at, 0x124),
                      (int)word_at(ext, at, 0x144), (int)word_at(ext, at, 0x208), (int)word_at(ext, at, 0x58),
                      (int)word_at(ext, at, 0x23c));
        for (u32 w = 0; w < 4; w++) {
            u32 o = 0x244u + 0x1cu * w;
            s32 id = word_at(ext, at, o);
            game_log_line("guest-scene: survey ent %d slot %u weapon %d level %d ammo %d%s", (int)e, (unsigned)w, (int)id,
                          (int)word_at(ext, at, o + 4u), (int)word_at(ext, at, o + 8u),
                          id >= 1 && id <= g_guest.weapon_def_count && (g_guest.weapon_defs[id - 1]->flags & 0x2u) ? " (fires a mesh)" : "");
        }
        game_log_line("guest-scene: survey ent %d textures %d, %u bytes, %d.%03d ms; beyond the effects' %d, %u bytes, %d.%03d ms",
                      (int)e, n, (unsigned)bytes, (int)ms, (int)(ms * 1000.0f) % 1000, own, (unsigned)own_bytes, (int)own_ms,
                      (int)(own_ms * 1000.0f) % 1000);
    }
    for (int i = 0; i < TEX_MAX && i < g_guest.texture_count; i++) {
        if (uni[i]) uni_n++, uni_bytes += g_guest.textures[i].mem_size, uni_ms += g_texMs[i];
    }
    for (int i = 0; i < TEX_MAX;) { /* the union's ids, for the play list */
        char line[200];
        int len = 0, k = 0;
        for (; i < TEX_MAX && k < 24; i++) {
            if (uni[i]) len += snprintf(line + len, sizeof line - (size_t)len, "%d,", i + 1), k++;
        }
        if (k > 0) game_log_line("guest-scene: survey union ids %s", line);
    }
    game_log_line("guest-scene: survey: all eight bosses (112, 117..124) %d textures, %u bytes, %d.%03d ms to load; with the "
                  "arena %u of %u (%s, margin %u)", uni_n, (unsigned)uni_bytes, (int)uni_ms, (int)(uni_ms * 1000.0f) % 1000,
                  (unsigned)(vram0 + uni_bytes), (unsigned)VRAM_CAP,
                  vram0 + uni_bytes + VRAM_MARGIN <= VRAM_CAP ? "fits" : "does not fit", (unsigned)VRAM_MARGIN);
}

/* A joined table: the arena's entries, then the guest's; returns what the world's table pointer becomes. */
static void *join(Merged *m, void *const *arena, s32 na, void *const *guest, s32 ng)
{
    for (s32 i = 0; i < na; i++) m->slot[1 + i] = arena[i];
    for (s32 i = 0; i < ng; i++) m->slot[1 + na + i] = guest[i];
    m->slot[0] = (void *)(uintptr_t)(u32)(na + ng);
    return &m->slot[1];
}

/* The word at kind-data offset off of the copied layers (layer i's template starts at at[i]); NULL: none covers it. */
static s32 *start_word(EntityLayerDef *const *copy, const u32 *at, s32 n, u32 off)
{
    for (s32 i = 0; i < n; i++) {
        if (off >= at[i] && off + 4u <= at[i] + copy[i]->data_size)
            return (s32 *)((u8 *)copy[i] + copy[i]->data_offset + (off - at[i]));
    }
    return NULL;
}

/* The copied layer definitions and description of guest entity ent (copy k); 0 when it can't be copied. The copies'
 * layer definitions follow the arena's, one copy's after another (g_saved.layer_count so far). */
static int copy_boss(const char *scene, s32 ent, int k)
{
    const StartValues *sv = find_starts(scene, ent);
    const EntityDesc *d;
    EntityLayerDef *copy[32];
    u32 at[32], used = g_bossUsed, ext = 0;
    s32 lay0 = g_base.layers + g_saved.layer_count;
    EntityDesc *desc;
    if (sv == NULL || ent < 1 || ent > g_guest.entity_count) {
        game_log_line("guest-scene: entity %d of %s not copied: its start values are not known", (int)ent, scene);
        return 0;
    }
    d = g_guest.entity_descs[ent - 1];
    if (d->layer_count > 32 || lay0 + d->layer_count > MERGE_CAP) return 0;
    for (s32 i = 0; i < d->layer_count; i++) {
        const EntityLayerDef *l = g_guest.layer_defs[d->layer_ids[i] - 1];
        u32 size = l->data_offset + l->data_size + l->vars_size;
        if (used + size + 4u > BOSS_BUF) return 0;
        copy[i] = (EntityLayerDef *)(g_bossBuf + used);
        Mem_Copy(copy[i], l, size);
        *(u16 *)(g_bossBuf + used + size) = 0; /* the start script: Yield */
        used = (used + size + 2u + 3u) & ~3u;
        at[i] = ext;
        ext += l->data_size;
        g_mLayers.slot[1 + lay0 + i] = copy[i];
    }
    for (u32 j = 0; j < sv->n; j++) {
        s32 *w = start_word(copy, at, d->layer_count, sv->v[j].off);
        if (w == NULL) continue;
        if (sv->v[j].is_float) *(f32 *)w = sv->v[j].f;
        else *w = sv->v[j].i;
    }
    {   /* the ids in its kind data: meshes, anim, hud icon, shadow mesh, unit definition, weapons */
        static const u16 k_meshes[] = {0x58, 0x5c, 0x60, 0x64, 0x68, 0x130};
        for (u32 j = 0; j < 6; j++) renum(start_word(copy, at, d->layer_count, k_meshes[j]), g_base.meshes);
        renum(start_word(copy, at, d->layer_count, 0x74), g_base.anims);
        renum(start_word(copy, at, d->layer_count, 0x11c), (s32)g_texBase);
        renum(start_word(copy, at, d->layer_count, 0x208), g_base.units);
        renum(start_word(copy, at, d->layer_count, 0x23c), g_base.weapons);
        for (u32 i = 0; i < 4; i++) {
            s32 *w = start_word(copy, at, d->layer_count, 0x244u + 0x1cu * i);
            s32 *again = start_word(copy, at, d->layer_count, 0x250u + 0x1cu * i);
            if (w != NULL && again != NULL && *again == *w) renum(again, g_base.weapons);
            renum(w, g_base.weapons);
        }
    }
    if (used + 0x1cu + 4u * (u32)d->layer_count + 4u > BOSS_BUF) return 0;
    desc = (EntityDesc *)(g_bossBuf + used);
    Mem_Copy(desc, d, 0x1c);
    for (s32 i = 0; i < d->layer_count; i++) desc->layer_ids[i] = lay0 + 1 + i;
    desc->script_offset = 0x1cu + 4u * (u32)d->layer_count;
    *(u32 *)((u8 *)desc + desc->script_offset) = 0; /* its start script: Yield */
    desc->script_var = -1;                           /* no script thread */
    g_saved.layer_count += d->layer_count;           /* the copies joined after the arena's layer definitions */
    g_bossDescs[k] = desc;
    {
        const s32 *w = start_word(copy, at, d->layer_count, 0x208);
        const s32 *m = start_word(copy, at, d->layer_count, 0x58);
        game_log_line("guest-scene: entity %d copied: %d layers, %u bytes, kind data %u; mesh %d unit def %d (arena ids)",
                      (int)ent, (int)d->layer_count, (unsigned)(used + desc->script_offset + 4u - g_bossUsed), (unsigned)ext,
                      m != NULL ? (int)*m : 0, w != NULL ? (int)*w : 0);
    }
    g_bossUsed = (used + desc->script_offset + 4u + 3u) & ~3u;
    return 1;
}

/* Joins the guest's tables to the arena's and copies entities ents[0..n). */
static void merge(const char *scene, const s32 *ents, int n)
{
    int copied = 0;
    GameWorld *w = &g_levelWorld;
    s32 gm = (s32)table_count(g_guest.meshes), ga = (s32)table_count(g_guest.anims),
        ge = (s32)table_count(g_guest.effect_defs);
    g_base.meshes = (s32)table_count(w->meshes);
    g_base.anims = (s32)table_count(w->anims);
    g_base.effects = (s32)table_count(w->effect_defs);
    g_base.units = w->unit_def_count;
    g_base.weapons = w->weapon_def_count;
    g_base.layers = w->layer_def_count;
    g_base.sounds = (s32)table_count(w->sound_defs);
    if (g_base.meshes + gm > MERGE_CAP || g_base.anims + ga > MERGE_CAP || g_base.effects + ge > MERGE_CAP ||
        g_base.units + g_guest.unit_def_count > MERGE_CAP || g_base.weapons + g_guest.weapon_def_count > MERGE_CAP ||
        g_base.layers + 32 > MERGE_CAP) {
        game_log_line("guest-scene: not joined: a table is over %d", MERGE_CAP);
        return;
    }
    g_texBase = (u32)w->texture_count;
    g_patchedCount = 0;
    for (s32 i = 0; i < g_guest.unit_def_count; i++) renum_unit(g_guest.unit_defs[i]);
    for (s32 i = 0; i < g_guest.weapon_def_count; i++) renum_weapon(g_guest.weapon_defs[i]);
    g_saved.layer_count = 0;
    g_bossUsed = 0;
    for (int k = 0; k < BOSSES; k++) g_bossDescs[k] = NULL;
    for (int k = 0; k < n && k < BOSSES; k++) copied += copy_boss(scene, ents[k], k);
    if (copied == 0) return;
    game_log_line("guest-scene: %d of %d copies made, %u bytes", copied, n, (unsigned)g_bossUsed);
    g_saved.meshes = w->meshes, g_saved.anims = w->anims, g_saved.effects = w->effect_defs;
    g_saved.units = w->unit_defs, g_saved.weapons = w->weapon_defs, g_saved.layers = w->layer_defs;
    g_saved.unit_count = w->unit_def_count, g_saved.weapon_count = w->weapon_def_count;
    w->meshes = (Mesh **)join(&g_mMeshes, (void *const *)w->meshes, g_base.meshes, (void *const *)g_guest.meshes, gm);
    w->anims = (void **)join(&g_mAnims, w->anims, g_base.anims, g_guest.anims, ga);
    w->effect_defs = (const struct EffectDef **)join(&g_mEffects, (void *const *)w->effect_defs, g_base.effects,
                                                     (void *const *)g_guest.effect_defs, ge);
    w->unit_defs = (struct UnitDef **)join(&g_mUnits, (void *const *)w->unit_defs, g_base.units,
                                           (void *const *)g_guest.unit_defs, g_guest.unit_def_count);
    w->weapon_defs = (struct WeaponDef **)join(&g_mWeapons, (void *const *)w->weapon_defs, g_base.weapons,
                                               (void *const *)g_guest.weapon_defs, g_guest.weapon_def_count);
    for (s32 i = 0; i < g_base.layers; i++) g_mLayers.slot[1 + i] = (void *)w->layer_defs[i];
    g_mLayers.slot[0] = (void *)(uintptr_t)(u32)(g_base.layers + g_saved.layer_count);
    w->layer_defs = (const struct EntityLayerDef **)&g_mLayers.slot[1];
    w->unit_def_count += g_guest.unit_def_count;
    w->weapon_def_count += g_guest.weapon_def_count;
    w->layer_def_count += g_saved.layer_count;
    g_texCount = (u32)g_guest.texture_count;
    g_merged = 1;
    for (int k = 0; k < 6; k++) { /* texture records, the guest's then the arena's (a check that its textures draw) */
        const SpriteTexture *t = k < 4 ? &g_guest.textures[k * 40] : &w->textures[(k - 4) * 40];
        game_log_line("guest-scene: %s texture %d: tsp %08x tcw %08x kind %u format %08x flags %08x addr %08x %dx%d mem %u alpha %u load %08x",
                      k < 4 ? "guest" : "arena", (k % 4) * 40 + 1, (unsigned)t->tsp_size, (unsigned)t->tcw,
                      (unsigned)t->surface_kind, (unsigned)t->pixel_format, (unsigned)t->surface_flags,
                      (unsigned)t->surface_addr, (int)t->width, (int)t->height, (unsigned)t->mem_size,
                      (unsigned)t->has_alpha, (unsigned)t->load_flags);
    }
    game_log_line("guest-scene: joined: guest ids follow the arena's meshes %d anims %d effects %d unit defs %d "
                  "weapon defs %d layer defs %d textures %u; %d id words renumbered; sounds onto the arena's %d",
                  (int)g_base.meshes, (int)g_base.anims, (int)g_base.effects, (int)g_base.units, (int)g_base.weapons,
                  (int)g_base.layers, (unsigned)g_texBase, g_patchedCount, (int)g_base.sounds);
}

static void unmerge(void)
{
    GameWorld *w = &g_levelWorld;
    g_litN = 0;
    for (int k = 0; k < BOSSES; k++) g_bossIds[k] = 0;
    if (!g_merged) return;
    w->meshes = g_saved.meshes, w->anims = g_saved.anims, w->effect_defs = g_saved.effects;
    w->unit_defs = g_saved.units, w->weapon_defs = g_saved.weapons, w->layer_defs = g_saved.layers;
    w->unit_def_count = g_saved.unit_count, w->weapon_def_count = g_saved.weapon_count;
    w->layer_def_count = g_base.layers;
    g_texBase = g_texCount = 0u;
    for (int k = 0; k < BOSSES; k++) g_bossDescs[k] = NULL;
    g_merged = 0;
}

/* Texture_Get (8c040e98): the guest's textures by their joined ids, the rest as the game looks them up. */
SpriteTexture *GuestScene_TextureGet(u32 texture_id)
{
    if (g_texCount != 0u && texture_id - 1u - g_texBase < g_texCount && texture_id - 1u >= g_texBase)
        return &g_guest.textures[texture_id - 1u - g_texBase];
    return Texture_Get(texture_id);
}

/* For Coop_SpawnEntities: copy k's description (k 0..7) to append to the arena's spawn list, or NULL. */
const EntityDesc *GuestScene_BossDesc(int k)
{
    if (!g_merged || g_world != &g_levelWorld || g_guestFor != g_levelWorld.mem.scene_data || k < 0 || k >= BOSSES) return NULL;
    return g_bossDescs[k];
}

static void lit_add(Entity *e)
{
    for (int i = 0; i < g_litN; i++) {
        if (g_lit[i] == e) return;
    }
    if (g_litN < BOSSES) g_lit[g_litN++] = e;
}

static f32 body_radius(const RigidBody *b)
{
    if (b != NULL && b->model != NULL) {
        const BodyShape *s = (const BodyShape *)((const u8 *)b->model + b->model->shape_offset);
        if (s->radius > 1.0f) return s->radius;
    }
    return 150.0f;
}

/* Copy k spawned as entity id. In play it is parked until a player takes it (battle_ai.c); a test's copy is placed on
 * the first game tick (GuestScene_DumpTick), once the start scripts have halted the arena's vehicles nobody chose. */
void GuestScene_BossSpawned(int k, s32 id)
{
    Entity *boss = g_world->entities[id - 1];
    lit_add(boss); /* its draw keeps its mission's rule (GuestScene_MeshNodeDraw) */
    g_bossSpawnN++;
    if (g_bossAuto && boss->ext.base != NULL && boss->body != NULL) { /* parked until a player takes it */
        boss->ext.b->value_148 = 0;
        boss->ext.unit->player_index_init = -1;
        Entity_HaltById(id);
        if (k >= 0 && k < BOSSES) g_bossIds[k] = g_bossTexOk[k] ? id : 0; /* short of textures it stays parked */
    } else if (!g_bossAuto) {
        if (boss->ext.base != NULL) boss->ext.unit->player_index_init = -1, boss->ext.unit->meter_shown = 0;
        g_bossPending = id;
    }
    game_log_line("guest-scene: boss copy is entity %d, kind %d, meter %d, state %08x, body %s", (int)id,
                  (int)boss->desc->kind, boss->ext.base != NULL ? (int)boss->ext.unit->meter_shown : -9,
                  (unsigned)boss->state_flags, boss->body != NULL ? "yes" : "no");
}

/* Rung r's boss copy's entity id in the arena running, for battle_ai.c; 0: none (not loaded, or textures missing). */
s32 GuestScene_BossUnit(int r)
{
    return g_world == &g_levelWorld && g_merged && r >= 0 && r < BOSSES ? g_bossIds[r] : 0;
}

/* The boss copy is drawn under its own mission's ambient light (its scene header's words 0..2, which Scene_Update
 * puts in g_ambientLight for the arena's every frame); --guest-boss-bright (a test) draws it under full white. */
static EntityFrameFn g_bossDraw;
static Entity *g_bossEnt;
static int g_bossLogged;
static Entity *g_bossP1;

static void boss_draw(Entity *e)
{
    u32 saved[3];
    for (int i = 0; i < 3; i++) saved[i] = g_ambientLight[i];
    if (host_arg("--guest-boss-bright") != NULL) {
        for (int i = 0; i < 3; i++) ((f32 *)g_ambientLight)[i] = 1.0f;
    } else {
        for (int i = 0; i < 3; i++) g_ambientLight[i] = g_guest.header_words[i];
    }
    if (!g_bossLogged) { /* once: what the draw is given */
        LibMeshPartIter it;
        const MeshNode *n = (const MeshNode *)e->body;
        int k = 0;
        g_bossLogged = 1;
        game_log_line("guest-scene: boss draw: mesh %p, node flags %08x, ext 0x8c %d, state %08x, frame fn wrapped",
                      (void *)n->mesh, (unsigned)n->flags, (int)*(const s32 *)((const u8 *)e->ext.base + 0x8c),
                      (unsigned)e->state_flags);
        for (void *g = n->mesh ? Lib_MeshPartIterBegin(&it, n->mesh) : NULL; g != NULL && k < 12;
             g = Lib_MeshPartIterNext(&it), k++) {
            const Material *m = ((Material *const *)g)[0];
            const SpriteTexture *t = ((SpriteTexture *const *)g)[1];
            if (m == NULL) { game_log_line("guest-scene:   group %d no material", k); continue; }
            game_log_line("guest-scene:   group %d material %p flags %02x c0 %d %d %d c1 %d %d %d alpha %d texture %p%s",
                          k, (const void *)m, (unsigned)m->flags, (int)(1000 * m->color0.r), (int)(1000 * m->color0.g),
                          (int)(1000 * m->color0.b), (int)(1000 * m->color1.r), (int)(1000 * m->color1.g),
                          (int)(1000 * m->color1.b), (int)(1000 * m->alpha), (const void *)t,
                          t != NULL && (uintptr_t)t > 0x10000 ? (t->has_alpha ? " alpha" : " opaque") : "");
        }
    }
    if (g_bossLogged < 6 || g_bossLogged % 240 == 0) { /* probe: why it may not show */
        MeshNode *n = (MeshNode *)e->body;
        Vec3 c[8], lo, hi;
        s32 vis = MeshNode_CullToFrustum(n), occ;
        MeshNode_GetBoundCorners(n, c);
        occ = Occluders_BoxVisible(c);
        lo = hi = c[0];
        for (int i = 1; i < 8; i++) {
            if (c[i].x < lo.x) lo.x = c[i].x; if (c[i].y < lo.y) lo.y = c[i].y; if (c[i].z < lo.z) lo.z = c[i].z;
            if (c[i].x > hi.x) hi.x = c[i].x; if (c[i].y > hi.y) hi.y = c[i].y; if (c[i].z > hi.z) hi.z = c[i].z;
        }
        if (g_bossP1 != NULL) {
            MeshNode *pn = (MeshNode *)g_bossP1->body;
            game_log_line("guest-scene: draw gate 0x1c02: boss %u (flags %08x), player 1 %u (flags %08x, ext 0x8c %d, state %08x)",
                          (unsigned)Shc_BitFieldGetU32(0x1c02u, &n->flags), (unsigned)n->flags,
                          (unsigned)Shc_BitFieldGetU32(0x1c02u, &pn->flags), (unsigned)pn->flags,
                          (int)*(const s32 *)((const u8 *)g_bossP1->ext.base + 0x8c), (unsigned)g_bossP1->state_flags);
        }
        if (g_bossP1 != NULL && g_bossLogged < 2) {
            const Entity *who[2] = { e, g_bossP1 };
            for (int w = 0; w < 2; w++) {
                const u32 *nw = (const u32 *)who[w]->body, *ew = (const u32 *)who[w];
                char line[400]; int at = 0;
                for (int i = 0x30 / 4; i < 0x60 / 4; i++) at += snprintf(line + at, sizeof line - at, " %08x", (unsigned)nw[i]);
                game_log_line("guest-scene: %s node 30..5c:%s", w ? "p1  " : "boss", line);
                at = 0;
                for (int i = 0; i < 0x60 / 4; i++) at += snprintf(line + at, sizeof line - at, " %08x", (unsigned)ew[i]);
                game_log_line("guest-scene: %s ent 00..5c:%s", w ? "p1  " : "boss", line);
            }
        }
        if (n->points != NULL)
            game_log_line("guest-scene: boss points[0] at %d %d %d, xform at %d %d %d", (int)n->points[0].pos.x,
                          (int)n->points[0].pos.y, (int)n->points[0].pos.z, (int)n->xform.pos.x, (int)n->xform.pos.y,
                          (int)n->xform.pos.z);
        game_log_line("guest-scene: boss draw %d: view %d, frustum %d, unoccluded %d, node flags %08x, box %d %d %d .. %d %d %d, state %08x",
                      g_bossLogged, (int)g_currentView, (int)vis, (int)occ, (unsigned)n->flags, (int)lo.x, (int)lo.y,
                      (int)lo.z, (int)hi.x, (int)hi.y, (int)hi.z, (unsigned)e->state_flags);
    }
    g_bossLogged++;
    {
        u32 r14 = sh4_r(14);
        if (host_arg("--guest-boss-skipdraw") == NULL) g_bossDraw(e);
        if (g_bossLogged < 8 || g_bossLogged % 240 == 1) {
            const u32 *mw = (const u32 *)((const MeshNode *)e->body)->mesh;
            const u32 *pw = g_bossP1 ? (const u32 *)((const MeshNode *)g_bossP1->body)->mesh : NULL;
            char line[600]; int at = 0;
            for (int i = 0; mw && i < 0x48 / 4; i++) at += snprintf(line + at, sizeof line - at, " %x", (unsigned)mw[i]);
            if (pw) at += snprintf(line + at, sizeof line - at, " | p1");
            for (int i = 0; pw && i < 0x48 / 4; i++) at += snprintf(line + at, sizeof line - at, " %x", (unsigned)pw[i]);
            if (g_bossLogged < 3) {
                const Entity *who[2] = { e, g_bossP1 };
                for (int w = 0; w < 2 && who[w] != NULL; w++) {
                    const MeshNode *wn = (const MeshNode *)who[w]->body;
                    const JointXform *jx = *(JointXform *const *)((const u8 *)wn + 0x48);
                    const JointPose *jp = Entity_GetJointPoses((Entity *)who[w]);
                    s32 nj = *(const s32 *)((const u8 *)wn->mesh + 0x18);
                    for (s32 j = 0; j < nj && j < 4; j++)
                        game_log_line("guest-scene: %s joint %d: posed at %d %d %d scale %d (x1000) row0 %d %d %d; pose %d %d %d scale %d (state %08x)",
                                      w ? "p1  " : "boss", (int)j, (int)jx[j].xform.pos.x, (int)jx[j].xform.pos.y,
                                      (int)jx[j].xform.pos.z, (int)(1000 * jx[j].scale), (int)(1000 * jx[j].xform.rot.row[0].x),
                                      (int)(1000 * jx[j].xform.rot.row[0].y), (int)(1000 * jx[j].xform.rot.row[0].z),
                                      jp ? (int)jp[j].pos.x : -9999, jp ? (int)jp[j].pos.y : -9999, jp ? (int)jp[j].pos.z : -9999,
                                      jp ? (int)(1000 * jp[j].scale) : -9999, (unsigned)who[w]->state_flags);
                }
            }
            game_log_line("guest-scene: boss draw wrote %d list bytes (r14 %08x -> %08x); mesh words:%s",
                          (int)(sh4_r(14) - r14), (unsigned)r14, (unsigned)sh4_r(14), g_bossLogged < 3 ? line : "");
        }
    }
    for (int i = 0; i < 3; i++) g_ambientLight[i] = saved[i];
}


/* Test log: the first groups of an entity's mesh, their material and texture, and where the tables are. */
static void log_groups(const Entity *e)
{
    LibMeshPartIter it;
    const MeshNode *n = (const MeshNode *)e->body;
    int k = 0;
    const u8 *gb = g_guestBuf;
    game_log_line("guest-scene: groups of %p: mesh %p; guest buffer %p..%p; materials: level %p shared %p guest %p",
                  (const void *)e, (const void *)n->mesh, (const void *)gb, (const void *)(gb + sizeof g_guestBuf),
                  WORLD_TABLE_1D4(&g_levelWorld), WORLD_TABLE_1D4(&g_sharedWorld), g_guest.table_1d4);
    for (const Entity *le = g_world->grid_list; le != NULL; le = ENTITY_EXT_GRID_NEXT(le->ext.base)) {
        const Light *l = (const Light *)le->body;
        game_log_line("guest-scene:   world light %p flags %08x colour %d %d %d rows %d %d %d / %d %d %d / %d %d %d pos %d %d %d far_sq %d",
                      (const void *)l, (unsigned)l->flags, (int)(1000 * l->color.r), (int)(1000 * l->color.g),
                      (int)(1000 * l->color.b), (int)(1000 * l->xform.rot.row[0].x), (int)(1000 * l->xform.rot.row[0].y),
                      (int)(1000 * l->xform.rot.row[0].z), (int)(1000 * l->xform.rot.row[1].x), (int)(1000 * l->xform.rot.row[1].y),
                      (int)(1000 * l->xform.rot.row[1].z), (int)(1000 * l->xform.rot.row[2].x), (int)(1000 * l->xform.rot.row[2].y),
                      (int)(1000 * l->xform.rot.row[2].z), (int)l->xform.pos.x, (int)l->xform.pos.y, (int)l->xform.pos.z,
                      (int)l->far_sq);
    }
    for (void *g = n->mesh ? Lib_MeshPartIterBegin(&it, n->mesh) : NULL; g != NULL && k < 40; g = Lib_MeshPartIterNext(&it), k++) {
        const Material *m = ((Material *const *)g)[0];
        const SpriteTexture *t = ((SpriteTexture *const *)g)[1];
        if (m == NULL) { game_log_line("guest-scene:   group %d no material", k); continue; }
        game_log_line("guest-scene:   group %d material %p flags %02x c0 %d %d %d c1 %d %d %d c2 %d %d %d alpha %d texture %p",
                      k, (const void *)m, (unsigned)m->flags, (int)(1000 * m->color0.r), (int)(1000 * m->color0.g),
                      (int)(1000 * m->color0.b), (int)(1000 * m->color1.r), (int)(1000 * m->color1.g),
                      (int)(1000 * m->color1.b), (int)(1000 * m->color2.r), (int)(1000 * m->color2.g),
                      (int)(1000 * m->color2.b), (int)(1000 * m->alpha), (const void *)t);
    }
}

/* Test log: a unit's state as spawned (health, fuel, weapons, size). */
static void log_unit(const char *what, s32 id, Entity *e)
{
    const UnitExt *u = ENTITY_UNIT(e);
    game_log_line("guest-scene: %s %d kind %d health %d/%d fuel %d/%d team %d meter %d pidx %d def %d radius %d state %08x",
                  what, (int)id, (int)e->desc->kind, (int)u->health, (int)u->max_health, (int)u->fuel, (int)u->fuel_max,
                  (int)u->team, (int)u->meter_shown, (int)u->player_index_init, (int)u->def_id,
                  (int)body_radius(e->body), (unsigned)e->state_flags);
    for (int w = 0; w < WEAPON_SLOT_COUNT; w++)
        game_log_line("guest-scene: %s %d slot %d weapon %d level %d ammo %d init %d/%d/%d %s", what, (int)id, w,
                      (int)u->slots[w].weapon, (int)u->slots[w].level, (int)u->slots[w].ammo, (int)u->slots[w].init_weapon,
                      (int)u->slots[w].init_level, (int)u->slots[w].init_ammo, u->slots[w].enabled != NULL ? "armed" : "empty");
}

/* --move-entity max (tests): the unit (kinds 10..12) with the most health that is not player 1's, after logging every
 * unit of 10000 health or more. */
static s32 strongest_unit(void)
{
    s32 best = 0, most = 0;
    for (s32 i = 0; i < WORLD_ENTITY_COUNT(g_world); i++) {
        Entity *e = g_world->entities[i];
        if (e == NULL || e->desc == NULL || e->desc->kind < 10 || e->desc->kind > 12 || e->ext.base == NULL) continue;
        if (ENTITY_UNIT(e)->max_health >= 10000) log_unit("big unit", i + 1, e);
        if (ENTITY_UNIT(e)->player_index_init == 0 && ENTITY_UNIT(e)->meter_shown > 0) continue;
        if (ENTITY_UNIT(e)->max_health > most) most = ENTITY_UNIT(e)->max_health, best = i + 1;
    }
    return best;
}

/* In front of player 1's unit: the first unit of player 1 that shows its meters and is not halted. */
static void place_boss(void)
{
    s32 id = g_bossPending;
    Entity *boss, *p1 = NULL;
    g_bossPending = 0;
    if (g_world != &g_levelWorld || id < 1 || id > WORLD_ENTITY_COUNT(g_world)) return;
    boss = g_world->entities[id - 1];
    for (s32 i = 0; i < WORLD_ENTITY_COUNT(g_world) && p1 == NULL; i++) {
        if (i == id - 1) continue;
        Entity *e = g_world->entities[i];
        if (e != NULL && e->desc != NULL && e->desc->kind >= 10 && e->desc->kind <= 12 && e->body != NULL &&
            e->ext.base != NULL && e->ext.unit->meter_shown > 0 && e->ext.unit->player_index_init == 0 &&
            !(e->state_flags & ENTITY_STATE_HALTED))
            p1 = e;
    }
    if (p1 == NULL || boss->body == NULL) {
        game_log_line("guest-scene: boss not placed: no unit of player 1");
        return;
    }
    if (boss->ext.base != NULL && boss->desc != NULL && boss->desc->kind >= 7) log_unit("placed unit", id, boss);
    {
        RigidBody *b = boss->body;
        const RigidBody *pb = p1->body;
        f32 d = 1.5f * (body_radius(pb) + body_radius(b)); /* 4x put it behind the room's wall */
        if (host_arg("--guest-boss-near") != NULL) d = body_radius(pb) + 250.0f; /* test: close in front of the camera */
        if (host_arg("--guest-boss-close") != NULL) d = 2.2f * body_radius(b); /* test: a close-up, player 1 not drawn */
        for (int r = 0; r < 3; r++)
            game_log_line("guest-scene: player 1 rot row %d %d %d %d (x1000)", r, (int)(1000.0f * pb->xform.rot.row[r].x),
                          (int)(1000.0f * pb->xform.rot.row[r].y), (int)(1000.0f * pb->xform.rot.row[r].z));
        b->xform.pos.x = pb->xform.pos.x - d * pb->xform.rot.row[2].x;
        b->xform.pos.y = pb->xform.pos.y + (host_arg("--guest-boss-close") != NULL ? 0.4f * body_radius(b) : 150.0f); /* it flies: it stays at the height it is given */
        b->xform.rot = pb->xform.rot; /* facing player 1's unit: turned half round about the vertical */
        b->xform.rot.row[0].x = -b->xform.rot.row[0].x, b->xform.rot.row[0].z = -b->xform.rot.row[0].z;
        b->xform.rot.row[1].x = -b->xform.rot.row[1].x, b->xform.rot.row[1].z = -b->xform.rot.row[1].z;
        b->xform.rot.row[2].x = -b->xform.rot.row[2].x, b->xform.rot.row[2].z = -b->xform.rot.row[2].z;
        b->xform.pos.z = pb->xform.pos.z - d * pb->xform.rot.row[2].z;
        b->rest_pos = b->xform.pos;
        ENTITY_UNIT(boss)->start_xf = b->xform; /* where righting itself puts it back */
        ENTITY_UNIT(boss)->start_xf_b = b->xform;
        if (host_arg("--guest-boss-close") != NULL) g_pinned = boss, g_pinXf = b->xform; /* held there each tick */
        /* Only for the probe: a port function in frame_fn loses the display-list pointer (r14) the game's draw
         * hands back, so whatever the wrapped draw writes is overwritten and the boss never shows. */
        if (host_arg("--guest-boss-probe") != NULL && boss->frame_fn != NULL && boss->frame_fn != (EntityFrameFn)boss_draw) {
            g_bossDraw = boss->frame_fn;
            boss->frame_fn = (EntityFrameFn)boss_draw;
            g_bossEnt = boss;
        }
        g_bossP1 = p1;
        if (host_arg("--guest-boss-probe") != NULL) log_groups(boss);
        lit_add(boss);
        if (host_arg("--guest-boss-bright") != NULL) /* test: the whole arena under white ambient light */
            for (int i = 0; i < 3; i++) ((f32 *)g_levelWorld.header_words)[i] = 1.0f;
        boss->event_flags |= ENTITY_EVENT_XFORM_SET;
        if (host_arg("--guest-boss-nopose") == NULL) Entity_UpdateMesh(boss, 1u); /* its posed points follow it */
        game_log_line("guest-scene: ambient light: the arena's %d %d %d, the guest's %d %d %d (x1000)",
                      (int)(1000.0f * ((const f32 *)g_levelWorld.header_words)[0]),
                      (int)(1000.0f * ((const f32 *)g_levelWorld.header_words)[1]),
                      (int)(1000.0f * ((const f32 *)g_levelWorld.header_words)[2]),
                      (int)(1000.0f * ((const f32 *)g_guest.header_words)[0]),
                      (int)(1000.0f * ((const f32 *)g_guest.header_words)[1]),
                      (int)(1000.0f * ((const f32 *)g_guest.header_words)[2]));
        if (host_arg("--guest-boss-mesh") != NULL) { /* draw test: player 1's model (its mesh ids too: the draw reads them) */
            u8 *bx = (u8 *)boss->ext.base;
            const u8 *px = (const u8 *)p1->ext.base;
            *(s32 *)(bx + 0x54) = *(const s32 *)(px + 0x54);
            *(s32 *)(bx + 0x58) = *(const s32 *)(px + 0x58);
            ((MeshNode *)b)->mesh = ((const MeshNode *)pb)->mesh;
        }
        game_log_line("guest-scene: boss at %d %d %d (radius %d), player 1's unit %d at %d %d %d (radius %d)",
                      (int)b->xform.pos.x, (int)b->xform.pos.y, (int)b->xform.pos.z, (int)body_radius(b),
                      (int)p1->value_84, (int)pb->xform.pos.x, (int)pb->xform.pos.y, (int)pb->xform.pos.z,
                      (int)body_radius(pb));
    }
}

/* The MeshNode_Draw wrap (game.json). An arena (scene group 9) draws every body with MESH_DRAW_CLEAR_COLOR2, but the
 * boss's own mission clears COLOR2 only for a body that is not HALTED_A: the boss is, so its COLOR2-only materials
 * (its white and red panels) keep their colour there and came out black here. Its body gets its mission's rule;
 * every other node, and every node with the option off, is drawn as the game draws it. */
#define BOSS_PANEL_DIFFUSE 2.5f
u32 GuestScene_MeshNodeDraw(MeshNode *node, u32 mode)
{
    static int s_close = -1;
    if (s_close < 0) s_close = host_arg("--guest-boss-close") != NULL;
    if (s_close && g_bossP1 != NULL && node == (MeshNode *)g_bossP1->body) return 0u; /* test: player 1's unit not drawn */
    Entity *lit = NULL;
    for (int i = 0; i < g_litN && lit == NULL; i++) {
        if (node == (MeshNode *)g_lit[i]->body) lit = g_lit[i];
    }
    if (lit != NULL && g_sceneIsGroup9 != 0) {
        mode &= ~2u;
        if ((lit->state_flags & ENTITY_STATE_HALTED_A) == 0 && g_useFirstViewport == 0) mode |= 2u;
    }
    if (lit != NULL && node->mesh != NULL &&
        host_arg("--guest-boss-spec-only") == NULL) {
        /* Its mission lights it with near spot lights; an arena's lights meet its COLOR2-only (specular) panels at a
         * flat angle and leave them near black. For its draw only, those panels also take their colour as
         * diffuse (BOSS_PANEL_DIFFUSE x COLOR2); the shared materials are restored at once. */
        enum { MAXM = 32 };
        Material *m[MAXM];
        u32 flags[MAXM];
        ColorRgbF c1[MAXM];
        int nm = 0;
        u32 ret;
        LibMeshPartIter it;
        for (void *g = Lib_MeshPartIterBegin(&it, node->mesh); g != NULL; g = Lib_MeshPartIterNext(&it)) {
            Material *mat = ((Material **)g)[0];
            int seen = 0;
            if (mat == NULL || (mat->flags & (MATERIAL_COLOR2 | MATERIAL_COLOR1)) != MATERIAL_COLOR2) continue;
            for (int i = 0; i < nm; i++) seen |= m[i] == mat;
            if (seen || nm == MAXM) continue;
            m[nm] = mat, flags[nm] = mat->flags, c1[nm] = mat->color1, nm++;
            mat->flags |= MATERIAL_COLOR1;
            mat->color1.r = BOSS_PANEL_DIFFUSE * mat->color2.r;
            mat->color1.g = BOSS_PANEL_DIFFUSE * mat->color2.g;
            mat->color1.b = BOSS_PANEL_DIFFUSE * mat->color2.b;
        }
        ret = MeshNode_Draw(node, mode);
        for (int i = 0; i < nm; i++) m[i]->flags = flags[i], m[i]->color1 = c1[i];
        return ret;
    }
    return MeshNode_Draw(node, mode);
}
