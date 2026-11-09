/* A second mission's resources in a battle arena: step 5 of the battle bots design (.work\bots16\design, "Real
 * bosses and Huggy Bear"). This first part only loads and measures; nothing of the guest is used yet.
 *
 * --guest-scene NAME[,ENT] (tests only): when a battle arena's entities spawn (Coop_SpawnEntities, before the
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

static GameWorld g_guest;              /* the guest's world, once loaded */
static u8 g_guestBuf[GUEST_BUF];       /* what the guest keeps; the arena's resource buffer is not touched */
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
static u32 guest_ghq_load(const char *path)
{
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
    Ghq_LoadEntry(&g_ghqFile, GHQ_TEXTURES, table);
    sh4_set_r(8, (u32)(uintptr_t)Debug_Alert);
    offsets = (const u32 *)(table + 4);
    for (s32 i = 0; i < world->texture_count; i++) {
        if (Texture_LoadFromMemory(&world->textures[i], g_resBufCur + offsets[i], 0u) == 0u)
            game_log_line("guest-scene: texture %d did not load", (int)i + 1);
    }
    world->sound_samples = NULL;
    world->sound_defs = NULL;
    world->table_1d4 = Ghq_LoadTable(GHQ_TABLE_3, NULL);
    world->meshes = Ghq_LoadTable(GHQ_MESHES, (GhqFixupFn)Ghq_ResolveMesh);
    world->anims = Ghq_LoadTable(GHQ_ANIMS, Ghq_NoFixup);
    world->effect_defs = Ghq_LoadTable(GHQ_EFFECTS, (GhqFixupFn)Ghq_ResolveEffect);
    world->fonts = Ghq_LoadTable(GHQ_FONTS, SpriteSet_Resolve);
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
    g_resBuf = g_resBufCur = g_guestBuf; /* the guest's own resource buffer while it loads */
    g_resBufEnd = g_guestBuf + sizeof g_guestBuf;
    vars = ResBuf_Alloc(GUEST_VARS);
    level = g_levelWorld;
    memset(&g_levelWorld, 0, sizeof g_levelWorld);
    g_levelWorld.mem.buffer_d8 = g_levelWorld.mem.buffer_d8_cur = vars;
    g_levelWorld.mem.buffer_d8_size = GUEST_VARS;
    g_world = &g_levelWorld;
    ok = guest_ghq_load(path);
    g_guest = g_levelWorld;
    g_levelWorld = level;
    g_world = &g_levelWorld;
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
    if (comma != NULL) log_entity((s32)atoi(comma + 1));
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
    if (!s_arg || g_world != &g_levelWorld || g_sceneIsGroup9 == 0) return;
    if (g_guestFor != NULL && g_guestFor == g_levelWorld.mem.scene_data) return; /* a restart: still loaded */
    guest_load(s_name);
}

/* Wraps Ghq_FreeScene (8c041c08): the guest's textures and sound bank go before the arena's. */
void GuestScene_FreeScene(void)
{
    if (g_guestFor != NULL && g_world == &g_levelWorld && g_levelWorld.mem.scene_data == g_guestFor) {
        u32 vram0 = g_textureMemUsed;
        Pvr_WaitRenderDone();
        for (s32 i = 0; g_guest.textures != NULL && i < g_guest.texture_count; i++) {
            if (g_renderMode == RENDER_MODE_PVR) Texture_FreeSurface(&g_guest.textures[i]);
            Mem_Zero(&g_guest.textures[i], 0x28);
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

void GuestScene_DumpTick(void)
{
    static int s_id = -1, s_ticks;
    static const void *s_scene;
    Entity *e;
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
        dump_words("ext", s_id, (const u8 *)e->ext.base, d->ext_size);
        if (e->vars != NULL) dump_words("vars", s_id, (const u8 *)e->vars, vars);
    }
    s_ticks++;
}
