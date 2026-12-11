/* Toy Commander's battle arenas: route maps for computer opponents (.work/battle-ai/DESIGN.md, "Navigation in
 * detail"). The game has no path finding, so when an arena (scene group 9) loads, this builds two maps from the
 * game's own collision, the same way every time, and ships no file:
 *
 *   ground  for kind-10 cars and tanks: a flood over a lattice of columns from the floor under each locator; a ray
 *           down in the next column finds the floor there, a ray up and two inside tests check the car's height
 *           fits, a ray at half its height that nothing is in the way, and the step (sampled half way when it is
 *           more than a step) is one a car climbs. Points at the map's edge need half a car's width clear, and
 *           floor a quarter of a car on.
 *   air     for kind-11 planes and kind-12 helicopters: a flood over a 3D lattice from above each locator, points
 *           pushed clear of every surface by the aircraft's radius and kept indoors (something above and below),
 *           linked where a tube of five parallel rays is clear, across a wall's thickness where the next point is
 *           shut; the ground map's nodes, lifted to flying height, join it through doorways too low for it.
 *
 * Flooding from the locators (where vehicles spawn and respawn) samples only where a vehicle can get to, never
 * the top of a ceiling or the house's outer walls, and keeps the bake short.
 *
 * Each layer is then thinned to a few hundred nodes: clusters grown over the fine graph, their centres linked where
 * the layer's own test passes along the straight line, else through doorway points string-pulled from the fine path.
 * Spacings and clearances come from the arena's own vehicle bodies (the units of every lobby choice are in it).
 *
 * Teleport zones (kind-7 zones: a body inside one is moved to the zone's Transform) are one-way links: both floods
 * also start where each zone lands, so a loft only a teleport reaches is mapped; a map node inside a zone keeps only
 * its links in, plus one out to the node where the zone lands; a link crossing a zone is dropped; and each zone gets an
 * entry node of its own (the floor under its middle), linked one way from the nodes about it. The maps' parts are
 * joined by their two-way links, and one part reaches another through the one-way ones (BattleNav_Reaches).
 *
 * Narrow ways: each ground link's free width is measured, the floor probed sideways from its middle line until it
 * drops away (a wall closes a side safely). Each node keeps its narrowest link's. String pulling never skips a narrow
 * node or a teleport's entry, so a route keeps to the map's measured links there; the route's points say how narrow
 * the way to them is and which are entries (BattleNav_PathInfo), and the bots slow and feel for the edges.
 *
 * Drops: from a ground node with a drop beside one of its links, the floor is probed outward in eight directions; past
 * the edge, a floor at most NAV_DROP_CARS car heights lower that a car fits on gets a node of its own, linked both ways
 * to the nearest node the ground test reaches from it, and a one-way link down from the top, when the two are in
 * different parts (a loft or a ledge, and the floor below it). So a loft only a teleport reaches has a way back. The
 * game's code has no fall damage: a unit's health falls only by tracer hits (Tracer_DamageEntity, 8c018234), explosions
 * (8c0475c0, 8c0479bc) and Entity_Damage (8c01fb80), which only the scripts call; and in f1b74bd's runs on MAGNUS cars
 * dropped up to 900 (16 car heights) in arena 4 and all drove on. String pulling keeps a drop's top and foot, and a
 * route says which of its points are reached by a drop (BattleNav_PathInfo), so a bot means to drive off there.
 *
 * The rays are the game's: Grid_WalkRayCells over the world's grid and RigidBody_CastRay on each body, against the
 * solid scenery only: kind-5 static bodies, and kind-8 targets (the arena's team buildings: cars hit them as they hit
 * walls, so a map that left them out ran roads through them, arena 6's (-1716, 196, 637) one), active ones, as the
 * game's own ray callbacks test them. The callback
 * here keeps its own list of bodies tested, so grid->stamp and every entity's grid_stamp are never touched. The ray
 * code keeps vectors in the emulated FPU registers (VecAcc_*, XMTRX), so they are saved before and put back after.
 *
 * Built only with --battle-nav-dump DIR (which writes DIR\arenaN.txt: the maps, the static bodies' boxes, the
 * locators and a path check), with computer opponents on (battle_ai.c, --battle-bots) or once a bot option calls
 * BattleNav_Request. Otherwise the wrapper only calls
 * Scripts_StartAll, and the game is unchanged. Wired in through game.json "wrap" (Scripts_StartAll, 8c0431de), which
 * Level_Begin calls once the grid holds the arena. */
#include "game.h"
#include "platform.h"
#include "game_log.h"
#include "battle_nav.h"
#include "battle_ai.h"

#define NAV_FINE_MAX 65536    /* fine lattice nodes of one layer */
#define NAV_EDGE_MAX 262144   /* fine links of one layer */
#define NAV_CELLS_MAX 131072  /* lattice cells over the grid, ground columns or air points (the spacing grows to fit) */
#define NAV_AIR_TARGET 6000   /* air lattice points wanted over the ground map's area and height */
#define NAV_NODE_MAX 1024     /* thinned nodes of one layer */
#define NAV_LINK_MAX 8192
#define NAV_SEED_TARGET 240   /* clusters wanted per layer: with doorway points, a few hundred nodes */
#define NAV_GROUND_MIN 12     /* fine nodes: smaller ground patches (a shelf, a wall top) are left out */
#define NAV_AIR_MIN 8
#define NAV_SEEN 32           /* bodies one ray remembers having tested */
#define NAV_FAR 3.0e38f
#define NAV_CHECK_PAIRS 200   /* path check: random start and goal points per layer */
#define NAV_CHECK_SHOWN 20    /* of which the dump keeps the routes */
#define NAV_TELE_MAX 16       /* teleport zones mapped (the arenas have 0..5) */
#define NAV_ONEWAY_MAX 512    /* one-way links of one layer: into and out of the nodes teleport zones hold */
#define NAV_WIDE 1.5f         /* a ground link's sides are probed for a drop out to this many car widths */
#define NAV_DROP_CARS 16.0f   /* a drop link falls at most this many car heights (see the top: no fall damage) */
#define NAV_DROP_PAIR 4       /* drop links kept from one part down to another */
#define NAV_DROP_APART 3.0f   /* car widths between the tops of the drops from one part to another */

/* ---- Graphs, thinning and A*: plain C with no game types, so they could move into the kit ---- */

typedef int (*NavClearFn)(void *ctx, const float *a, const float *b);

typedef struct NavGraph {
    int count;              /* nodes */
    const float (*pos)[3];
    const int *first;       /* [count + 1]: node i links to to[first[i] .. first[i + 1] - 1] */
    const int *to;
    const float *len;
} NavGraph;

typedef struct NavMap {
    int nodes, links, seeds; /* nodes [0, seeds) are cluster centres, the rest doorway points */
    int overflow;            /* nodes or links that did not fit */
    int oneway;              /* one-way links oa[i] -> ob[i] (teleports, drops), listed after the two-way ones */
    float pos[NAV_NODE_MAX][3];
    int la[NAV_LINK_MAX], lb[NAV_LINK_MAX];
    int oa[NAV_ONEWAY_MAX], ob[NAV_ONEWAY_MAX];
    char odrop[NAV_ONEWAY_MAX]; /* 1: the one-way link is a drop off an edge (a car drives off it on purpose) */
    float width[NAV_NODE_MAX]; /* ground: the free width between drops of the node's narrowest link; NAV_FAR: none */
    int tele[NAV_NODE_MAX];    /* the teleport (g_tele) whose zone holds the node, so a vehicle there is sent on; -1 */
    int first[NAV_NODE_MAX + 1], to[2 * NAV_LINK_MAX + NAV_ONEWAY_MAX];
    float len[2 * NAV_LINK_MAX + NAV_ONEWAY_MAX];
} NavMap;

static float nav_sqrt(float x) { return x > 0.0f ? sh4_fsqrt_rm(x) : 0.0f; }

static float nav_dist(const float *a, const float *b)
{
    float dx = a[0] - b[0], dy = a[1] - b[1], dz = a[2] - b[2];
    return nav_sqrt(dx * dx + dy * dy + dz * dz);
}

/* Links as adjacency lists (first/to/len), from count nodes, edges two-way pairs and oneway one-way pairs oa -> ob
 * (a one-way link's length is its straight distance, so A*'s estimate never overrates it). fill: count ints of
 * scratch. */
static void nav_csr(int count, const float (*pos)[3], const int *ea, const int *eb, int edges, const int *oa,
                    const int *ob, int oneway, int *first, int *to, float *len, int *fill)
{
    int i;
    for (i = 0; i <= count; i++) first[i] = 0;
    for (i = 0; i < edges; i++) first[ea[i] + 1]++, first[eb[i] + 1]++;
    for (i = 0; i < oneway; i++) first[oa[i] + 1]++;
    for (i = 0; i < count; i++) first[i + 1] += first[i], fill[i] = first[i];
    for (i = 0; i < edges; i++) {
        float d = nav_dist(pos[ea[i]], pos[eb[i]]);
        to[fill[ea[i]]] = eb[i], len[fill[ea[i]]++] = d;
        to[fill[eb[i]]] = ea[i], len[fill[eb[i]]++] = d;
    }
    for (i = 0; i < oneway; i++) to[fill[oa[i]]] = ob[i], len[fill[oa[i]]++] = nav_dist(pos[oa[i]], pos[ob[i]]);
}

/* One search at a time: distances, the node each came from, a heap of open nodes keyed by distance (plus the
 * estimate to the goal for A*). Only the nodes touched are reset afterwards. */
static float g_dist[NAV_FINE_MAX];
static int g_prev[NAV_FINE_MAX], g_label[NAV_FINE_MAX], g_at[NAV_FINE_MAX];
static float g_key[NAV_FINE_MAX];
static int g_heap[NAV_FINE_MAX], g_heapCount;
static int g_touched[NAV_FINE_MAX], g_touchedCount;
static int g_searchReady;

static void heap_swap(int i, int j)
{
    int a = g_heap[i], b = g_heap[j];
    g_heap[i] = b, g_heap[j] = a, g_at[b] = i, g_at[a] = j;
}

static void heap_up(int i)
{
    while (i > 0 && g_key[g_heap[(i - 1) / 2]] > g_key[g_heap[i]]) heap_swap(i, (i - 1) / 2), i = (i - 1) / 2;
}

static void heap_down(int i)
{
    for (;;) {
        int l = 2 * i + 1, r = l + 1, m = i;
        if (l < g_heapCount && g_key[g_heap[l]] < g_key[g_heap[m]]) m = l;
        if (r < g_heapCount && g_key[g_heap[r]] < g_key[g_heap[m]]) m = r;
        if (m == i) return;
        heap_swap(i, m), i = m;
    }
}

static int heap_pop(void)
{
    int n = g_heap[0];
    heap_swap(0, --g_heapCount);
    g_at[n] = -2; /* closed */
    heap_down(0);
    return n;
}

static void search_reset(void)
{
    int i;
    if (!g_searchReady) {
        for (i = 0; i < NAV_FINE_MAX; i++) g_dist[i] = NAV_FAR, g_at[i] = -1;
        g_searchReady = 1;
    }
    for (i = 0; i < g_touchedCount; i++) g_dist[g_touched[i]] = NAV_FAR, g_at[g_touched[i]] = -1;
    g_touchedCount = g_heapCount = 0;
}

/* Reaches n at distance d from prev with label; est: the estimate to the goal (0 for Dijkstra). */
static void search_offer(int n, float d, int prev, int label, float est)
{
    if (g_at[n] == -2 || d >= g_dist[n]) return;
    if (g_dist[n] == NAV_FAR) g_touched[g_touchedCount++] = n;
    g_dist[n] = d, g_prev[n] = prev, g_label[n] = label, g_key[n] = d + est;
    if (g_at[n] < 0) g_heap[g_heapCount] = n, g_at[n] = g_heapCount++;
    heap_up(g_at[n]);
}

typedef struct NavSearch {
    const NavGraph *g;
    const char *skip;   /* nodes left out (NULL: none) */
    const int *owner;   /* when set, only nodes owned by oa or ob */
    int oa, ob;
    float limit;        /* nothing further than this */
    int goal;           /* stop there (-1: none); A* toward it */
} NavSearch;

/* From each of the sources (labelled by their index) over the graph; returns the goal when reached, else -1.
 * g_dist, g_prev and g_label hold the result until the next search_reset. */
static int nav_search(const NavSearch *s, const int *src, int count)
{
    const NavGraph *g = s->g;
    int i;
    search_reset();
    for (i = 0; i < count; i++) {
        search_offer(src[i], 0.0f, -1, i, s->goal >= 0 ? nav_dist(g->pos[src[i]], g->pos[s->goal]) : 0.0f);
    }
    while (g_heapCount > 0) {
        int n = heap_pop();
        if (n == s->goal) return n;
        for (i = g->first[n]; i < g->first[n + 1]; i++) {
            int t = g->to[i];
            float d = g_dist[n] + g->len[i];
            if (d > s->limit || (s->skip != NULL && s->skip[t])) continue;
            if (s->owner != NULL && s->owner[t] != s->oa && s->owner[t] != s->ob) continue;
            search_offer(t, d, n, g_label[n], s->goal >= 0 ? nav_dist(g->pos[t], g->pos[s->goal]) : 0.0f);
        }
    }
    return -1;
}

/* Connected parts: comp[n] (-1 for a skipped node); returns how many. */
static int nav_components(const NavGraph *g, const char *skip, int *comp, int *queue)
{
    int n, parts = 0;
    for (n = 0; n < g->count; n++) comp[n] = -1;
    for (n = 0; n < g->count; n++) {
        int head = 0, tail = 0;
        if (comp[n] >= 0 || (skip != NULL && skip[n])) continue;
        comp[n] = parts, queue[tail++] = n;
        while (head < tail) {
            int u = queue[head++], i;
            for (i = g->first[u]; i < g->first[u + 1]; i++) {
                int t = g->to[i];
                if (comp[t] < 0 && (skip == NULL || !skip[t])) comp[t] = parts, queue[tail++] = t;
            }
        }
        parts++;
    }
    return parts;
}

/* Cluster centres: in node order, each node no centre yet reaches within radius becomes one. Returns how many,
 * or -1 past max. */
static int nav_seed(const NavGraph *g, const char *skip, float radius, int *seeds, int max, char *covered)
{
    NavSearch s = {0};
    int n, count = 0, i;
    s.g = g, s.skip = skip, s.limit = radius, s.goal = -1;
    for (n = 0; n < g->count; n++) covered[n] = 0;
    for (n = 0; n < g->count; n++) {
        if (covered[n] || (skip != NULL && skip[n])) continue;
        if (count == max) return -1;
        seeds[count++] = n;
        nav_search(&s, &n, 1);
        for (i = 0; i < g_touchedCount; i++) covered[g_touched[i]] = 1;
    }
    return count;
}

static unsigned char g_linkBits[NAV_NODE_MAX * NAV_NODE_MAX / 8]; /* map links made */
static unsigned char g_pairBits[NAV_NODE_MAX * NAV_NODE_MAX / 8]; /* cluster pairs joined */

static int map_node(NavMap *m, const float *p)
{
    if (m->nodes == NAV_NODE_MAX) {
        m->overflow++;
        return -1;
    }
    m->pos[m->nodes][0] = p[0], m->pos[m->nodes][1] = p[1], m->pos[m->nodes][2] = p[2];
    m->width[m->nodes] = NAV_FAR, m->tele[m->nodes] = -1;
    return m->nodes++;
}

static void map_link(NavMap *m, int a, int b)
{
    int bit = a < b ? a * NAV_NODE_MAX + b : b * NAV_NODE_MAX + a;
    if (a < 0 || b < 0 || a == b || (g_linkBits[bit >> 3] & (1 << (bit & 7)))) return;
    if (m->links == NAV_LINK_MAX) {
        m->overflow++;
        return;
    }
    g_linkBits[bit >> 3] |= (unsigned char)(1 << (bit & 7));
    m->la[m->links] = a, m->lb[m->links++] = b;
}

/* Thins a fine graph into m: clusters about the seeds (owner[n], the cluster of fine node n), their centres linked
 * where clear() holds, else through points string-pulled from the fine path between them, so the thinned map joins
 * whatever the fine one joins. path: fine-node scratch. */
static void nav_thin(const NavGraph *g, const char *skip, const int *seeds, int seed_count, NavClearFn clear, void *ctx,
                     NavMap *m, int *owner, int *path, int *fill)
{
    NavSearch s = {0};
    int n, i;
    m->nodes = m->links = m->overflow = m->oneway = 0;
    m->seeds = seed_count;
    for (i = 0; i < (int)sizeof g_linkBits; i++) g_linkBits[i] = g_pairBits[i] = 0;
    for (i = 0; i < seed_count; i++) map_node(m, g->pos[seeds[i]]);
    s.g = g, s.skip = skip, s.limit = NAV_FAR, s.goal = -1;
    nav_search(&s, seeds, seed_count);
    for (n = 0; n < g->count; n++) owner[n] = g_dist[n] < NAV_FAR ? g_label[n] : -1;
    for (n = 0; n < g->count; n++) {
        for (i = g->first[n]; i < g->first[n + 1]; i++) {
            int t = g->to[i], a = owner[n], b = owner[t], pair, len = 0, k, j, prev;
            if (t < n || a < 0 || b < 0 || a == b) continue;
            pair = a < b ? a * NAV_NODE_MAX + b : b * NAV_NODE_MAX + a;
            if (g_pairBits[pair >> 3] & (1 << (pair & 7))) continue; /* these clusters are joined already */
            g_pairBits[pair >> 3] |= (unsigned char)(1 << (pair & 7));
            if (clear(ctx, m->pos[a], m->pos[b])) {
                map_link(m, a, b);
                continue;
            }
            /* the fine path between the two centres, inside the two clusters */
            s.owner = owner, s.oa = a, s.ob = b, s.goal = seeds[b];
            if (nav_search(&s, &seeds[a], 1) < 0) {
                s.owner = NULL, s.goal = -1;
                continue;
            }
            s.owner = NULL, s.goal = -1;
            for (k = seeds[b]; k >= 0; k = g_prev[k]) path[len++] = k;
            for (k = 0; k < len / 2; k++) j = path[k], path[k] = path[len - 1 - k], path[len - 1 - k] = j;
            prev = a;
            for (k = 0; k < len - 1;) {
                for (j = len - 1; j > k + 1 && !clear(ctx, g->pos[path[k]], g->pos[path[j]]); j--) {
                }
                if (j == len - 1) {
                    map_link(m, prev, b);
                } else {
                    int c = map_node(m, g->pos[path[j]]);
                    map_link(m, prev, c);
                    prev = c;
                }
                k = j;
            }
        }
    }
    nav_csr(m->nodes, (const float (*)[3])m->pos, m->la, m->lb, m->links, m->oa, m->ob, m->oneway, m->first, m->to,
            m->len, fill);
}

static NavGraph map_graph(const NavMap *m)
{
    NavGraph g;
    g.count = m->nodes, g.pos = (const float (*)[3])m->pos, g.first = m->first, g.to = m->to, g.len = m->len;
    return g;
}

/* A* over a map from node a to node b: the nodes of the route into path (at most max); returns how many, or -1. */
static int nav_astar(const NavMap *m, int a, int b, int *path, int max)
{
    NavGraph g = map_graph(m);
    NavSearch s = {0};
    int n, count = 0, k;
    s.g = &g, s.limit = NAV_FAR, s.goal = b;
    if (nav_search(&s, &a, 1) != b) return -1;
    for (n = b; n >= 0; n = g_prev[n]) count++;
    if (count > max) return -1;
    for (n = b, k = count - 1; n >= 0; n = g_prev[n]) path[k--] = n;
    return count;
}

/* String pulling: from each point, on to the furthest later one clear() reaches. Returns the points kept (into out,
 * at most max; the first point is left out, the last kept), or -1 when they do not fit. */
static int nav_pull(const float (*pts)[3], int count, NavClearFn clear, void *ctx, float (*out)[3], int max)
{
    int k = 0, j, kept = 0;
    while (k < count - 1) {
        for (j = count - 1; j > k + 1 && !clear(ctx, pts[k], pts[j]); j--) {
        }
        if (kept == max) return -1;
        out[kept][0] = pts[j][0], out[kept][1] = pts[j][1], out[kept][2] = pts[j][2];
        kept++;
        k = j;
    }
    return kept;
}

/* ---- The game's collision: rays and inside tests against the arena's solid scenery ---- */

/* The emulated FPU registers the game's ray code works in (runtime/sh4_rt.c): fr0..fr15, XMTRX, r8..r14, r4..r7. */
extern u32 port_sh4_fr[16];
extern u32 port_sh4_xf[16];
extern u32 port_sh4_gs[7];
extern u32 port_sh4_ro[4];

typedef BattleNavRegs FpuSave;

static void fpu_save(FpuSave *s)
{
    int i;
    for (i = 0; i < 16; i++) s->fr[i] = port_sh4_fr[i], s->xf[i] = port_sh4_xf[i];
    for (i = 0; i < 7; i++) s->gs[i] = port_sh4_gs[i];
    for (i = 0; i < 4; i++) s->ro[i] = port_sh4_ro[i];
}

static void fpu_restore(const FpuSave *s)
{
    int i;
    for (i = 0; i < 16; i++) port_sh4_fr[i] = s->fr[i], port_sh4_xf[i] = s->xf[i];
    for (i = 0; i < 7; i++) port_sh4_gs[i] = s->gs[i];
    for (i = 0; i < 4; i++) port_sh4_ro[i] = s->ro[i];
}

void BattleNav_SaveRegs(BattleNavRegs *s) { fpu_save(s); }
void BattleNav_RestoreRegs(const BattleNavRegs *s) { fpu_restore(s); }

__declspec(dllimport) int __stdcall QueryPerformanceCounter(long long *count);
__declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long *freq);

static double now_ms(void)
{
    long long t, f;
    QueryPerformanceCounter(&t);
    QueryPerformanceFrequency(&f);
    return (double)t * 1000.0 / (double)f;
}

static u32 g_rays, g_insides, g_casts; /* g_casts: RigidBody_CastRay calls, the rays' main cost */

/* Solid scenery: a kind-5 static body or a kind-8 target (a team's building) a game ray would test (active, not
 * halted). */
static int solid(const Entity *e)
{
    return e->desc != NULL && (e->desc->kind == ENTITY_KIND_STATIC || e->desc->kind == ENTITY_KIND_TARGET) && e->body != NULL &&
           (e->state_flags & (ENTITY_STATE_HALTED | ENTITY_STATE_ACTIVE)) == ENTITY_STATE_ACTIVE;
}

/* A shape list's first record is a bounding shape inside its bounding sphere (s08.h), so what misses the sphere
 * misses the body: the game's own first test, done here before calling it. */
static const ShapeBound *body_bound(const RigidBody *body) { return &SHAPE_BODY(body->shapes)->bound; }

/* 0 when the ray of q, up to its nearest hit so far, misses the body's bounding sphere (padded a unit). */
static int ray_near(const RigidBody *body, const GridQuery *q)
{
    const ShapeBound *b = body_bound(body);
    f32 cx = body->xform.pos.x + b->center.x - q->origin.x, cy = body->xform.pos.y + b->center.y - q->origin.y;
    f32 cz = body->xform.pos.z + b->center.z - q->origin.z, r = b->radius + 1.0f;
    f32 t = cx * q->dir.x + cy * q->dir.y + cz * q->dir.z, cc = cx * cx + cy * cy + cz * cz;
    if (cc <= r * r) return 1;
    if (t + r < 0.0f || t - r > q->hit_dist) return 0;
    return cc - t * t <= r * r;
}

typedef struct NavRay {
    GridQuery q;               /* first: the walk passes it to the callback */
    const Entity *seen[NAV_SEEN];
    int seen_count;
} NavRay;

/* Grid_WalkRayCells callback: GridCell_RayHitBodies' test on the cell's solid scenery, with the bodies tested
 * remembered here rather than by stamping them. 0 once the nearest hit is in this cell. */
static s32 ray_cell(s32 x, s32 y, s32 z, GridQuery *gq)
{
    NavRay *r = (NavRay *)gq;
    SpatialGrid *grid = g_world->mem.grid;
    GridLink *link = grid->cells[x + y * grid->dim_x + z * grid->dim_x * grid->dim_y].head;
    for (; link != NULL; link = link->next) {
        Entity *e;
        Vec3 hit = {0.0f, 0.0f, 0.0f};
        f32 d;
        int i;
        if (link->type != GRID_LINK_ENTITY || !solid(link->entity)) continue;
        e = link->entity;
        if (e->body->shapes == NULL || e->body->model == NULL || !ray_near(e->body, gq)) continue; /* a sure miss */
        for (i = 0; i < r->seen_count && r->seen[i] != e; i++) {
        }
        if (i < r->seen_count) continue;
        if (r->seen_count < NAV_SEEN) r->seen[r->seen_count++] = e;
        g_casts++;
        d = RigidBody_CastRay(e->body, &hit, &gq->origin, &gq->dir);
        if (d >= 0.0f && d < gq->hit_dist) gq->hit_dist = d, gq->hit_pos = hit, gq->hit = (u32)(uintptr_t)e;
    }
    if (gq->hit != 0) {
        f32 cx = (gq->hit_pos.x - grid->min.x) * grid->cell_size.x;
        f32 cy = (gq->hit_pos.y - grid->min.y) * grid->cell_size.y;
        f32 cz = (gq->hit_pos.z - grid->min.z) * grid->cell_size.z;
        if ((s32)cx == x && (s32)cy == y && (s32)cz == z) return 0;
    }
    return 1;
}

/* The first solid surface the segment a..b enters (a ray starting inside a body passes out of it unseen).
 * 1 with the point in *hit, else 0. */
static int ray(const Vec3 *a, const Vec3 *b, Vec3 *hit)
{
    SpatialGrid *grid = g_world->mem.grid;
    NavRay r;
    f32 dx = b->x - a->x, dy = b->y - a->y, dz = b->z - a->z;
    f32 len = nav_sqrt(dx * dx + dy * dy + dz * dz);
    if (len <= 0.0f) return 0;
    r.q.ignore = NULL;
    r.q.origin = *a;
    r.q.dir.x = dx / len, r.q.dir.y = dy / len, r.q.dir.z = dz / len;
    r.q.max_dist = r.q.hit_dist = len;
    r.q.hit_pos.x = r.q.hit_pos.y = r.q.hit_pos.z = 0.0f;
    r.q.hit = 0;
    r.seen_count = 0;
    g_rays++;
    Grid_WalkRayCells(&grid->min, &grid->cell_size, grid->dim_x, grid->dim_y, a->x, a->y, a->z, r.q.dir.x, r.q.dir.y,
                      r.q.dir.z, grid->dim_z, ray_cell, &r.q, len);
    if (r.q.hit == 0) return 0;
    if (hit != NULL) *hit = r.q.hit_pos;
    return 1;
}

static int ray_xyz(f32 ax, f32 ay, f32 az, f32 bx, f32 by, f32 bz, Vec3 *hit)
{
    Vec3 a, b;
    a.x = ax, a.y = ay, a.z = az, b.x = bx, b.y = by, b.z = bz;
    return ray(&a, &b, hit);
}

/* A body's shape records: the one record, or past the bounding record the count after it. */
static int shape_list(const RigidBody *body, const BodyShape **out, int max)
{
    const BodyShape *s = body->shapes;
    s32 count;
    int n = 0;
    if (s == NULL || body->model == NULL) return 0;
    count = body->model->shape_count;
    if (count <= 0) {
        out[0] = s;
        return 1;
    }
    for (; n < count && n < max; n++) {
        s = Shape_Next(s);
        out[n] = s;
    }
    return n;
}

/* 1 when p is inside a solid body (Shape_ContainsPoint on the shapes of the bodies in its grid cell). */
static int inside(f32 x, f32 y, f32 z)
{
    SpatialGrid *grid = g_world->mem.grid;
    GridLink *link;
    Vec3 p;
    s32 cx = (s32)((x - grid->min.x) * grid->cell_size.x), cy = (s32)((y - grid->min.y) * grid->cell_size.y);
    s32 cz = (s32)((z - grid->min.z) * grid->cell_size.z);
    g_insides++;
    if (x < grid->min.x || y < grid->min.y || z < grid->min.z || cx >= grid->dim_x || cy >= grid->dim_y ||
        cz >= grid->dim_z) {
        return 0;
    }
    p.x = x, p.y = y, p.z = z;
    for (link = grid->cells[cx + cy * grid->dim_x + cz * grid->dim_x * grid->dim_y].head; link != NULL; link = link->next) {
        const BodyShape *shapes[64];
        RigidBody *body;
        int n, i;
        if (link->type != GRID_LINK_ENTITY || !solid(link->entity)) continue;
        body = link->entity->body;
        if (body->shapes == NULL || body->model == NULL) continue;
        {
            const ShapeBound *b = body_bound(body);
            f32 dx = x - body->xform.pos.x - b->center.x, dy = y - body->xform.pos.y - b->center.y;
            f32 dz = z - body->xform.pos.z - b->center.z;
            if (dx * dx + dy * dy + dz * dz > b->radius * b->radius + 1.0f) continue; /* outside its bounding sphere */
        }
        if (body->model->shape_count > 0 && !Shape_ContainsPoint(&p, &body->xform.pos, body->shapes)) continue;
        n = shape_list(body, shapes, 64);
        for (i = 0; i < n; i++) {
            if (Shape_ContainsPoint(&p, &body->xform.pos, shapes[i])) return 1;
        }
    }
    return 0;
}

/* ---- Sizes: the arena's vehicles ---- */

typedef struct Box3 {
    f32 lo[3], hi[3];
} Box3;

static void box_empty(Box3 *b)
{
    b->lo[0] = b->lo[1] = b->lo[2] = NAV_FAR;
    b->hi[0] = b->hi[1] = b->hi[2] = -NAV_FAR;
}

/* Grows b by the point (x, y, z) padded by pad, first turned into the body's frame when rot is given. */
static void box_add(Box3 *b, const Mat3 *rot, f32 x, f32 y, f32 z, f32 pad)
{
    f32 p[3];
    int i;
    if (rot != NULL) {
        p[0] = rot->row[0].x * x + rot->row[1].x * y + rot->row[2].x * z;
        p[1] = rot->row[0].y * x + rot->row[1].y * y + rot->row[2].y * z;
        p[2] = rot->row[0].z * x + rot->row[1].z * y + rot->row[2].z * z;
    } else {
        p[0] = x, p[1] = y, p[2] = z;
    }
    for (i = 0; i < 3; i++) {
        if (p[i] - pad < b->lo[i]) b->lo[i] = p[i] - pad;
        if (p[i] + pad > b->hi[i]) b->hi[i] = p[i] + pad;
    }
}

/* Grows b by one shape record (positions relative to its owner), in the frame rot turns into. */
static void box_shape(Box3 *b, const BodyShape *s, const Mat3 *rot)
{
    const ShapeBody *sb = SHAPE_BODY(s);
    int i;
    if (s->type == BODY_SHAPE_BOX) {
        const BoxBody *x = &sb->box;
        for (i = 0; i < 8; i++) {
            f32 a = (i & 1) ? x->half_size.x : -x->half_size.x, c = (i & 2) ? x->half_size.y : -x->half_size.y;
            f32 e = (i & 4) ? x->half_size.z : -x->half_size.z;
            box_add(b, rot, x->center.x + x->axes.row[0].x * a + x->axes.row[1].x * c + x->axes.row[2].x * e,
                    x->center.y + x->axes.row[0].y * a + x->axes.row[1].y * c + x->axes.row[2].y * e,
                    x->center.z + x->axes.row[0].z * a + x->axes.row[1].z * c + x->axes.row[2].z * e, 0.0f);
        }
    } else if (s->type == BODY_SHAPE_HULL) {
        for (i = 0; i < HULL_CORNERS; i++) {
            box_add(b, rot, sb->hull.corners[i].x, sb->hull.corners[i].y, sb->hull.corners[i].z, 0.0f);
        }
    } else if (s->type == BODY_SHAPE_CYLINDER) {
        const CylinderBody *c = &sb->cylinder;
        f32 r = c->radius_a > c->radius_b ? c->radius_a : c->radius_b;
        box_add(b, rot, c->end_a.x, c->end_a.y, c->end_a.z, r);
        box_add(b, rot, c->end_b.x, c->end_b.y, c->end_b.z, r);
    } else {
        box_add(b, rot, sb->bound.center.x, sb->bound.center.y, sb->bound.center.z, sb->bound.radius);
    }
}

/* Kinds 10, 11, 12: the largest width (x), height (y) and length (z) of a body of that kind, in its own frame. */
typedef struct KindSize {
    int units, measured;
    f32 size[3];
} KindSize;

static void measure_vehicles(KindSize *ks)
{
    s32 i;
    for (i = 0; i < 3; i++) ks[i].units = ks[i].measured = 0, ks[i].size[0] = ks[i].size[1] = ks[i].size[2] = 0.0f;
    for (i = 0; i < WORLD_ENTITY_COUNT(g_world); i++) {
        Entity *e = g_world->entities[i];
        const BodyShape *shapes[64];
        KindSize *k;
        Box3 b;
        int n, j;
        if (e == NULL || e->desc == NULL || e->desc->kind < 10 || e->desc->kind > 12 || e->body == NULL) continue;
        k = &ks[e->desc->kind - 10];
        k->units++;
        n = shape_list(e->body, shapes, 64);
        if (n == 0) continue;
        box_empty(&b);
        for (j = 0; j < n; j++) box_shape(&b, shapes[j], &e->body->xform.rot);
        k->measured++;
        for (j = 0; j < 3; j++) {
            if (b.hi[j] - b.lo[j] > k->size[j]) k->size[j] = b.hi[j] - b.lo[j];
        }
    }
}

/* ---- The bake ---- */

typedef struct NavParams {
    f32 car_w, car_h, step, slope; /* a car's width and height; the step it climbs; the most rise per run */
    f32 fine;                      /* ground lattice spacing */
    f32 fly_r, air_fine;           /* an aircraft's radius; air lattice spacing */
} NavParams;

typedef struct LayerStats {
    int fine, fine_links, kept, parts, biggest, small_parts;
    u32 rays, insides;
    double ms, thin_ms; /* the whole layer; of which thinning */
    int check_pairs, check_reached;
    double check_ms;
} LayerStats;

static NavParams g_p;
static KindSize g_sizes[3];
static NavMap g_maps[NAV_LAYERS];
static LayerStats g_stats[NAV_LAYERS];
static int g_ready, g_requested, g_bakes;
static int g_mapPart[NAV_LAYERS][NAV_NODE_MAX];  /* the connected part of each map node */
static int g_partNodes[NAV_LAYERS][NAV_NODE_MAX]; /* nodes in each part */
static int g_parts[NAV_LAYERS], g_mainPart[NAV_LAYERS];

/* The fine graph of the layer being built. Both layers are flood fills over a lattice, started from the arena's
 * locators (where vehicles spawn and respawn), so only places a vehicle can get to are sampled: the tops of a
 * ceiling or of the house's outer walls never are. Lattice directions: 0 +x, 1 -x, 2 +y, 3 -y, 4 +z, 5 -z (d ^ 1
 * is the way back). */
static const int k_axis[6][3] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
static const int k_flat[4] = {0, 1, 4, 5}; /* the ground's four */
static float g_fpos[NAV_FINE_MAX][3];
static int g_fcount;
static int g_ea[NAV_EDGE_MAX], g_eb[NAV_EDGE_MAX], g_ecount;
static int g_first[NAV_FINE_MAX + 1], g_to[2 * NAV_EDGE_MAX], g_fill[NAV_FINE_MAX];
static float g_len[2 * NAV_EDGE_MAX];
static char g_skip[NAV_FINE_MAX], g_covered[NAV_FINE_MAX];
static char g_fbad[NAV_FINE_MAX]; /* a lattice point that turned out shut (no vehicle fits there) */
static unsigned char g_ftried[NAV_FINE_MAX], g_flinked[NAV_FINE_MAX]; /* directions tested, and joined (bit d) */
static int g_fnext[NAV_FINE_MAX], g_fcell[NAV_FINE_MAX]; /* ground: the next node in the same column; the cell */
static int g_comp[NAV_FINE_MAX], g_owner[NAV_FINE_MAX], g_scratch[NAV_FINE_MAX], g_seeds[NAV_NODE_MAX];
static int g_cellHead[NAV_CELLS_MAX]; /* ground: a column's first node (-1 none); air: a cell's node (-1 untried, -2 shut) */

static int fine_node(f32 x, f32 y, f32 z, int cell)
{
    int n = g_fcount;
    if (n == NAV_FINE_MAX) return -1;
    g_fpos[n][0] = x, g_fpos[n][1] = y, g_fpos[n][2] = z;
    g_fcell[n] = cell, g_fnext[n] = -1, g_fbad[n] = 0, g_ftried[n] = g_flinked[n] = 0;
    return g_fcount++;
}

static void fine_edge(int a, int b, int d)
{
    if (g_ecount < NAV_EDGE_MAX) g_ea[g_ecount] = a, g_eb[g_ecount++] = b;
    g_flinked[a] |= (unsigned char)(1 << d), g_flinked[b] |= (unsigned char)(1 << (d ^ 1));
}

/* The fine graph without its shut points. */
static NavGraph fine_graph(void)
{
    NavGraph g;
    int i, kept = 0;
    for (i = 0; i < g_ecount; i++) {
        if (!g_fbad[g_ea[i]] && !g_fbad[g_eb[i]]) g_ea[kept] = g_ea[i], g_eb[kept++] = g_eb[i];
    }
    g_ecount = kept;
    nav_csr(g_fcount, (const float (*)[3])g_fpos, g_ea, g_eb, g_ecount, NULL, NULL, 0, g_first, g_to, g_len, g_fill);
    g.count = g_fcount, g.pos = (const float (*)[3])g_fpos, g.first = g_first, g.to = g_to, g.len = g_len;
    return g;
}

/* A car fits standing on the floor at (x, y, z): nothing solid at its feet or middle, nothing above within its
 * height. (Its width is checked by the links and, at the edges of the map, by edge_room.) */
static int ground_fits(f32 x, f32 y, f32 z)
{
    f32 foot = y + g_p.car_h * 0.05f;
    return !inside(x, foot, z) && !inside(x, y + g_p.car_h * 0.5f, z) && !ray_xyz(x, foot, z, x, y + g_p.car_h, z, NULL);
}

/* The floor under (x, z) between heights top and bottom: 1 and *y when there is one. */
static int floor_at(f32 x, f32 z, f32 top, f32 bottom, f32 *y)
{
    Vec3 hit;
    if (!ray_xyz(x, top, z, x, bottom, z, &hit)) return 0;
    *y = hit.y;
    return 1;
}

/* Ground between two floor points a car can drive: the floor sampled every half lattice step rises or falls no
 * more than a step plus the slope over that run; with tube: also clear at half and nine tenths of its height
 * along the middle, and at half height half its width to each side. */
static int ground_way(const float *a, const float *b, int tube)
{
    f32 dx = b[0] - a[0], dz = b[2] - a[2], run = nav_sqrt(dx * dx + dz * dz), seg, rise, prev = a[1];
    int n = (int)(run / (g_p.fine * 0.5f)) + 1, i;
    seg = run / (f32)n;
    rise = g_p.step + seg * g_p.slope;
    for (i = 1; i <= n; i++) {
        f32 t = (f32)i / (f32)n, x = a[0] + dx * t, z = a[2] + dz * t, ey = a[1] + (b[1] - a[1]) * t, y;
        f32 hi = (prev > ey ? prev : ey) + g_p.car_h * 0.5f, lo = (prev < ey ? prev : ey) - rise - g_p.car_h * 0.1f;
        if (i == n) {
            y = b[1];
        } else if (!floor_at(x, z, hi, lo, &y)) {
            return 0;
        }
        if (y - prev > rise || prev - y > rise) return 0;
        prev = y;
    }
    if (tube) {
        f32 h1 = g_p.car_h * 0.5f, h2 = g_p.car_h * 0.9f, sx = 0.0f, sz = 0.0f;
        if (run > 0.0f) sx = -dz / run * g_p.car_w * 0.45f, sz = dx / run * g_p.car_w * 0.45f;
        if (ray_xyz(a[0], a[1] + h1, a[2], b[0], b[1] + h1, b[2], NULL)) return 0;
        if (ray_xyz(b[0], b[1] + h1, b[2], a[0], a[1] + h1, a[2], NULL)) return 0; /* back too: a may sit in a face */
        if (ray_xyz(a[0], a[1] + h2, a[2], b[0], b[1] + h2, b[2], NULL)) return 0;
        if (ray_xyz(a[0] + sx, a[1] + h1, a[2] + sz, b[0] + sx, b[1] + h1, b[2] + sz, NULL)) return 0;
        if (ray_xyz(a[0] - sx, a[1] + h1, a[2] - sz, b[0] - sx, b[1] + h1, b[2] - sz, NULL)) return 0;
    }
    return 1;
}

static int ground_clear(void *ctx, const float *a, const float *b)
{
    (void)ctx;
    return ground_way(a, b, 1);
}

/* A tube of five parallel rays an aircraft's radius wide (the four outer ones at 0.7 of it). */
static int air_clear(void *ctx, const float *a, const float *b)
{
    f32 d[3], u[3], v[3], len, r = g_p.fly_r * 0.7f;
    int i;
    (void)ctx;
    if (ray_xyz(a[0], a[1], a[2], b[0], b[1], b[2], NULL)) return 0;
    if (ray_xyz(b[0], b[1], b[2], a[0], a[1], a[2], NULL)) return 0; /* back too: a may sit in a face */
    d[0] = b[0] - a[0], d[1] = b[1] - a[1], d[2] = b[2] - a[2];
    len = nav_sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    if (len <= 0.0f) return 1;
    d[0] /= len, d[1] /= len, d[2] /= len;
    len = nav_sqrt(d[0] * d[0] + d[2] * d[2]); /* u: level and across the way (x when the way is vertical) */
    if (len > 0.01f) {
        u[0] = -d[2] / len, u[1] = 0.0f, u[2] = d[0] / len;
    } else {
        u[0] = 1.0f, u[1] = 0.0f, u[2] = 0.0f;
    }
    v[0] = d[1] * u[2] - d[2] * u[1], v[1] = d[2] * u[0] - d[0] * u[2], v[2] = d[0] * u[1] - d[1] * u[0];
    for (i = 0; i < 4; i++) {
        const f32 *o = i < 2 ? u : v;
        f32 s = (i & 1) ? -r : r;
        if (ray_xyz(a[0] + o[0] * s, a[1] + o[1] * s, a[2] + o[2] * s, b[0] + o[0] * s, b[1] + o[1] * s,
                    b[2] + o[2] * s, NULL)) {
            return 0;
        }
    }
    return 1;
}

static NavClearFn layer_clear(int layer) { return layer == NAV_GROUND ? ground_clear : air_clear; }

/* ---- Teleports ----
 * A kind-7 zone (ZONE_KIND_TELEPORT) moves a body inside it to its Transform (Entity_UpdateZones, 8c046402, copies
 * zone->data.teleport to &body->xform); its shapes, relative to its origin, are where it takes a body. The scene's zone
 * table is g_world->zones, grid_object_count records of their own size (as Scene_ScaleGravityZones walks it).
 * Gravity zones (kinds 4 and 5: a car drives on walls and ceilings there) would join the maps here, their surfaces as
 * areas of their own; that is a later step, and they are left out. */
typedef struct NavTele {
    const Zone *zone;
    Box3 box;              /* its shapes' bounds, in the world */
    float dest[3];         /* where it sends a body */
    int entry[NAV_LAYERS]; /* its entry node on each map (-1: none) */
    int land[NAV_LAYERS];  /* the node a vehicle it sends on drives to from there (-1: none) */
    int from[NAV_LAYERS];  /* the first node linked into its entry (the log's) */
} NavTele;

static NavTele g_tele[NAV_TELE_MAX];
static int g_teleCount, g_teleZones; /* zones mapped; kind-7 zones in the scene */
static int g_narrowLinks;            /* ground links narrower than BATTLE_NAV_NARROW cars (the log's) */

static void gather_teleports(void)
{
    const Zone *z = g_world->zones;
    s32 i, k;
    g_teleCount = g_teleZones = 0;
    for (i = 0; z != NULL && i < g_world->grid_object_count; i++) {
        if (z->kind == ZONE_KIND_TELEPORT && z->shape_count > 0) {
            g_teleZones++;
            if (g_teleCount < NAV_TELE_MAX) {
                NavTele *t = &g_tele[g_teleCount++];
                const BodyShape *s = ZONE_SHAPES(z);
                const f32 o[3] = {z->origin.x, z->origin.y, z->origin.z};
                box_empty(&t->box);
                for (k = 0; k < z->shape_count; k++) {
                    box_shape(&t->box, s, NULL);
                    s = Shape_Next(s);
                }
                for (k = 0; k < 3; k++) t->box.lo[k] += o[k], t->box.hi[k] += o[k];
                t->zone = z;
                t->dest[0] = z->data.teleport.pos.x, t->dest[1] = z->data.teleport.pos.y, t->dest[2] = z->data.teleport.pos.z;
                for (k = 0; k < NAV_LAYERS; k++) t->entry[k] = t->land[k] = t->from[k] = -1;
            }
        }
        if (z->unknown_08 == 0) break; /* a record with no size: no further one can be found */
        z = (const Zone *)((const u8 *)z + z->unknown_08);
    }
}

/* The teleport whose zone a vehicle at p is in (a car standing on the floor at p: its foot, middle or top), or -1. */
static int tele_hit(int layer, const float *p)
{
    static const f32 k_up[3] = {0.1f, 0.5f, 0.9f};
    int t, k, heights = layer == NAV_GROUND ? 3 : 1;
    for (t = 0; t < g_teleCount; t++) {
        const NavTele *z = &g_tele[t];
        for (k = 0; k < heights; k++) {
            Vec3 q;
            q.x = p[0], q.y = p[1] + (layer == NAV_GROUND ? g_p.car_h * k_up[k] : 0.0f), q.z = p[2];
            if (q.x < z->box.lo[0] || q.x > z->box.hi[0] || q.y < z->box.lo[1] || q.y > z->box.hi[1] ||
                q.z < z->box.lo[2] || q.z > z->box.hi[2]) {
                continue;
            }
            if (Zone_ContainsPoint(&q, z->zone)) return t;
        }
    }
    return -1;
}

/* Leaves out the shut points and the fine nodes of parts smaller than min; fills the layer's part counts. */
static void drop_small(const NavGraph *g, int min, LayerStats *st)
{
    int parts = nav_components(g, g_fbad, g_comp, g_scratch), n, p;
    for (p = 0; p < parts; p++) g_fill[p] = 0;
    for (n = 0; n < g->count; n++) {
        if (g_comp[n] >= 0) g_fill[g_comp[n]]++;
    }
    st->fine = st->kept = st->parts = st->biggest = st->small_parts = 0;
    for (p = 0; p < parts; p++) {
        st->fine += g_fill[p];
        if (g_fill[p] < min) {
            st->small_parts++;
        } else {
            st->parts++;
            st->kept += g_fill[p];
            if (g_fill[p] > st->biggest) st->biggest = g_fill[p];
        }
    }
    for (n = 0; n < g->count; n++) g_skip[n] = (char)(g_comp[n] < 0 || g_fill[g_comp[n]] < min);
    st->fine_links = g_ecount;
}

/* Thins the fine graph into the layer's map, the cluster size grown until the centres fit. */
static void thin_layer(int layer, const NavGraph *g, f32 spacing, int kept)
{
    f32 radius = spacing * nav_sqrt((f32)kept / (3.14159f * (f32)NAV_SEED_TARGET)); /* a cluster per target, if round */
    int seeds = -1, tries;
    double t0 = now_ms();
    if (radius < spacing * 3.0f) radius = spacing * 3.0f;
    for (tries = 0; tries < 40; tries++, radius *= 1.2f) {
        seeds = nav_seed(g, g_skip, radius, g_seeds, NAV_SEED_TARGET, g_covered);
        if (seeds >= 0) break;
    }
    if (seeds < 0) seeds = 0;
    nav_thin(g, g_skip, g_seeds, seeds, layer_clear(layer), NULL, &g_maps[layer], g_owner, g_scratch, g_fill);
    g_stats[layer].thin_ms = now_ms() - t0;
}

/* A lattice over the grid: spacing s, the first cell's centre o, cells along each axis n (n[1] is 1 for the
 * ground's columns). Cell (i, j, k) is number (k * n[1] + j) * n[0] + i. */
typedef struct Lattice {
    f32 s, o[3];
    int n[3];
} Lattice;

/* A lattice of spacing at least s over the grid, grown until its cells fit; with flat, columns only. */
static void lattice_fit(Lattice *l, f32 s, int flat)
{
    SpatialGrid *grid = g_world->mem.grid;
    const f32 lo[3] = {grid->min.x, grid->min.y, grid->min.z}, hi[3] = {grid->max.x, grid->max.y, grid->max.z};
    int i;
    if (s <= 1.0f) s = 1.0f;
    for (;; s *= 1.05f) {
        for (i = 0; i < 3; i++) {
            l->n[i] = (flat && i == 1) ? 1 : (int)((hi[i] - lo[i]) / s);
            if (l->n[i] < 1) l->n[i] = 1;
        }
        if ((double)l->n[0] * l->n[1] * l->n[2] <= (double)NAV_CELLS_MAX) break;
    }
    l->s = s;
    for (i = 0; i < 3; i++) l->o[i] = lo[i] + 0.5f * s;
    for (i = 0; i < l->n[0] * l->n[1] * l->n[2]; i++) g_cellHead[i] = -1;
}

/* The cell holding p (clamped to the lattice), its centre written back into p. */
static int lattice_cell(const Lattice *l, f32 *p)
{
    int i, c[3];
    for (i = 0; i < 3; i++) {
        c[i] = (int)((p[i] - l->o[i]) / l->s + 0.5f);
        if (c[i] < 0) c[i] = 0;
        if (c[i] >= l->n[i]) c[i] = l->n[i] - 1;
        p[i] = l->o[i] + (f32)c[i] * l->s;
    }
    return (c[2] * l->n[1] + c[1]) * l->n[0] + c[0];
}

/* The neighbour of cell along direction d, or -1 off the lattice; its centre in p. */
static int lattice_step(const Lattice *l, int cell, int d, f32 *p)
{
    int c[3], i;
    c[0] = cell % l->n[0], c[1] = (cell / l->n[0]) % l->n[1], c[2] = cell / (l->n[0] * l->n[1]);
    for (i = 0; i < 3; i++) {
        c[i] += k_axis[d][i];
        if (c[i] < 0 || c[i] >= l->n[i]) return -1;
        p[i] = l->o[i] + (f32)c[i] * l->s;
    }
    return (c[2] * l->n[1] + c[1]) * l->n[0] + c[0];
}

/* The ground node of column col at floor height y: the one there already, else a new one (shut when no car fits);
 * -1 when the fine graph is full. */
static int ground_node(int col, f32 x, f32 y, f32 z)
{
    int n;
    for (n = g_cellHead[col]; n >= 0; n = g_fnext[n]) {
        f32 d = g_fpos[n][1] - y;
        if (d < 0.0f) d = -d;
        if (d <= g_p.car_h * 0.05f) return n;
    }
    n = fine_node(x, y, z, col);
    if (n < 0) return -1;
    g_fnext[n] = g_cellHead[col], g_cellHead[col] = n;
    g_fbad[n] = (char)!ground_fits(x, y, z);
    return n;
}

/* From ground node a to the next column each way: the floor there within a climb (sampled half way when it is
 * more than a step off), with nothing in the way at half the car's height. */
static void ground_expand(const Lattice *l, int a)
{
    f32 ya = g_fpos[a][1], rise = g_p.step + l->s * g_p.slope, half = g_p.step + l->s * 0.5f * g_p.slope;
    f32 h = g_p.car_h * 0.5f;
    int k;
    for (k = 0; k < 4; k++) {
        int d = k_flat[k], col, b;
        f32 p[3], yb, ym;
        if (g_ftried[a] & (1 << d)) continue;
        col = lattice_step(l, g_fcell[a], d, p);
        if (col < 0 || !floor_at(p[0], p[2], ya + rise, ya - rise, &yb)) continue;
        b = ground_node(col, p[0], yb, p[2]);
        if (b < 0) continue;
        g_ftried[b] |= (unsigned char)(1 << (d ^ 1));
        if (g_fbad[b]) continue;
        if (yb - ya > g_p.step || ya - yb > g_p.step) {
            f32 mx = (g_fpos[a][0] + p[0]) * 0.5f, mz = (g_fpos[a][2] + p[2]) * 0.5f;
            if (!floor_at(mx, mz, (ya > yb ? ya : yb) + half, (ya < yb ? ya : yb) - half, &ym)) continue;
            if (ym - ya > half || ya - ym > half || ym - yb > half || yb - ym > half) continue;
        }
        if (ray_xyz(g_fpos[a][0], ya + h, g_fpos[a][2], p[0], yb + h, p[2], NULL)) continue;
        fine_edge(a, b, d);
    }
}

/* Room for the car's width at the map's edge: a node with no link some way shuts when something solid is within
 * half a car that way, or when the floor does not go on for half a car that way (the top of a fence or a beam
 * narrower than a car is no road). A node linked every way has a lattice step clear all round. */
static void edge_room(int n)
{
    f32 r = g_p.car_w * 0.5f, x = g_fpos[n][0], y = g_fpos[n][1], z = g_fpos[n][2], h = y + g_p.car_h * 0.5f, fy;
    int k;
    for (k = 0; k < 4; k++) {
        const int *a = k_axis[k_flat[k]];
        f32 ax = (f32)a[0] * r, az = (f32)a[2] * r;
        if (g_flinked[n] & (1 << k_flat[k])) continue;
        if (ray_xyz(x, h, z, x + ax, h, z + az, NULL) ||
            !floor_at(x + ax, z + az, y + g_p.step, y - g_p.step, &fy)) {
            g_fbad[n] = 1;
            return;
        }
    }
}

static void link_teleports(int layer);
static void measure_widths(void);
static void link_drops(void);
static void to_floor(int layer, const float *p, float *out);

static void bake_ground(void)
{
    SpatialGrid *grid = g_world->mem.grid;
    LayerStats *st = &g_stats[NAV_GROUND];
    Lattice l;
    f32 s = g_p.car_w;
    int i, n, tries;
    NavGraph g;
    double t0 = now_ms();
    u32 r0 = g_rays, i0 = g_insides;
    for (tries = 0; tries < 6; tries++, s *= 1.3f) { /* the spacing grows when the flood does not fit */
        lattice_fit(&l, s, 1);
        g_fcount = g_ecount = 0;
        for (i = 0; i < g_world->locator_count; i++) { /* the floor under each locator */
            const Vec3 *loc = &g_world->locators[i].pos;
            f32 p[3], y;
            int col;
            p[0] = loc->x, p[1] = l.o[1], p[2] = loc->z;
            col = lattice_cell(&l, p);
            if (floor_at(p[0], p[2], loc->y + g_p.car_h, grid->min.y, &y)) ground_node(col, p[0], y, p[2]);
        }
        for (i = 0; i < g_teleCount; i++) { /* and the floor where each teleport lands: a loft only it reaches */
            const float *d = g_tele[i].dest;
            f32 p[3], y;
            int col;
            p[0] = d[0], p[1] = l.o[1], p[2] = d[2];
            col = lattice_cell(&l, p);
            if (floor_at(p[0], p[2], d[1] + g_p.car_h, grid->min.y, &y)) ground_node(col, p[0], y, p[2]);
        }
        for (n = 0; n < g_fcount; n++) {
            if (!g_fbad[n]) ground_expand(&l, n);
        }
        if (g_fcount < NAV_FINE_MAX) break;
    }
    g_p.fine = l.s;
    for (n = 0; n < g_fcount; n++) {
        if (!g_fbad[n]) edge_room(n);
    }
    g = fine_graph();
    drop_small(&g, NAV_GROUND_MIN, st);
    thin_layer(NAV_GROUND, &g, l.s, st->kept);
    link_teleports(NAV_GROUND);
    measure_widths();
    link_drops();
    st->rays = g_rays - r0, st->insides = g_insides - i0, st->ms = now_ms() - t0;
}

/* An open point for an aircraft: not inside anything, and pushed until nothing is within its radius along the six
 * axes. 1 when it ends clear, with p moved. */
static int air_point(f32 *p)
{
    f32 r = g_p.fly_r;
    int pass, i;
    for (pass = 0; pass < 3; pass++) {
        f32 push[3] = {0.0f, 0.0f, 0.0f};
        int blocked = 0;
        if (inside(p[0], p[1], p[2])) return 0;
        for (i = 0; i < 6; i++) {
            Vec3 hit;
            f32 d[3];
            d[0] = (f32)k_axis[i][0], d[1] = (f32)k_axis[i][1], d[2] = (f32)k_axis[i][2];
            if (ray_xyz(p[0], p[1], p[2], p[0] + d[0] * r, p[1] + d[1] * r, p[2] + d[2] * r, &hit)) {
                f32 gap = (hit.x - p[0]) * d[0] + (hit.y - p[1]) * d[1] + (hit.z - p[2]) * d[2];
                f32 move = (r - gap) * 1.05f;
                push[0] -= d[0] * move, push[1] -= d[1] * move, push[2] -= d[2] * move;
                blocked = 1;
            }
        }
        if (!blocked) {
            /* the same rays cast inward: a ray from inside a body passes out unseen, so these find a point just
             * inside a face (a tilted plate in arena 6 that the contains test let through) */
            for (i = 0; i < 6; i++) {
                if (ray_xyz(p[0] + k_axis[i][0] * r, p[1] + k_axis[i][1] * r, p[2] + k_axis[i][2] * r, p[0], p[1], p[2],
                            NULL)) {
                    return 0;
                }
            }
            return 1;
        }
        p[0] += push[0], p[1] += push[1], p[2] += push[2];
    }
    return 0;
}

/* Indoors: something solid straight above p and straight below it. Without this the flood leaves through an open
 * doorway and fills the grid's whole sky, over the ceiling and under the floor. */
static int roofed(const f32 *p)
{
    SpatialGrid *grid = g_world->mem.grid;
    return ray_xyz(p[0], p[1], p[2], p[0], grid->min.y, p[2], NULL) && ray_xyz(p[0], p[1], p[2], p[0], grid->max.y, p[2], NULL);
}

/* The air node of a lattice cell, its centre p pushed clear first; -1 when the cell is shut. */
static int air_node(int cell, f32 *p)
{
    int n;
    if (g_cellHead[cell] != -1) return g_cellHead[cell] >= 0 ? g_cellHead[cell] : -1;
    if (!air_point(p) || !roofed(p) || (n = fine_node(p[0], p[1], p[2], cell)) < 0) {
        g_cellHead[cell] = -2;
        return -1;
    }
    g_cellHead[cell] = n;
    return n;
}

/* Doorways a car drives through are mostly too low or narrow for the air lattice: the ground map's nodes, lifted
 * an aircraft's radius above their floor, join the air map along the ground map's links and to the nearest air
 * points around them. */
static void air_lift(const Lattice *l)
{
    static int s_lift[NAV_NODE_MAX];
    const NavMap *m = &g_maps[NAV_GROUND];
    int i, k;
    for (i = 0; i < m->nodes; i++) {
        f32 p[3];
        p[0] = m->pos[i][0], p[1] = m->pos[i][1] + g_p.fly_r * 1.2f, p[2] = m->pos[i][2];
        s_lift[i] = air_point(p) && roofed(p) ? fine_node(p[0], p[1], p[2], -1) : -1;
    }
    for (k = 0; k < m->links; k++) {
        int a = s_lift[m->la[k]], b = s_lift[m->lb[k]];
        if (a >= 0 && b >= 0 && air_clear(NULL, g_fpos[a], g_fpos[b])) fine_edge(a, b, 0);
    }
    for (i = 0; i < m->nodes; i++) {
        int a = s_lift[i], cand[27], count = 0, c[3], dx, dy, dz, j, joined = 0;
        f32 q[3], dist[27];
        if (a < 0) continue;
        q[0] = g_fpos[a][0], q[1] = g_fpos[a][1], q[2] = g_fpos[a][2];
        k = lattice_cell(l, q);
        c[0] = k % l->n[0], c[1] = (k / l->n[0]) % l->n[1], c[2] = k / (l->n[0] * l->n[1]);
        for (dz = -1; dz <= 1; dz++) { /* the air points of the 27 cells about it, nearest first */
            for (dy = -1; dy <= 1; dy++) {
                for (dx = -1; dx <= 1; dx++) {
                    int x = c[0] + dx, y = c[1] + dy, z = c[2] + dz, n;
                    f32 dn;
                    if (x < 0 || x >= l->n[0] || y < 0 || y >= l->n[1] || z < 0 || z >= l->n[2]) continue;
                    n = g_cellHead[(z * l->n[1] + y) * l->n[0] + x];
                    if (n < 0) continue;
                    dn = nav_dist(g_fpos[a], g_fpos[n]);
                    for (j = count++; j > 0 && dist[j - 1] > dn; j--) dist[j] = dist[j - 1], cand[j] = cand[j - 1];
                    dist[j] = dn, cand[j] = n;
                }
            }
        }
        for (j = 0; j < count && joined < 2; j++) {
            if (air_clear(NULL, g_fpos[a], g_fpos[cand[j]])) fine_edge(a, cand[j], 0), joined++;
        }
    }
}

static void bake_air(void)
{
    SpatialGrid *grid = g_world->mem.grid;
    LayerStats *st = &g_stats[NAV_AIR];
    Lattice l;
    f32 lo[3], hi[3], s, vol;
    int i, n, d, tries, any = 0;
    NavGraph g;
    double t0 = now_ms();
    u32 r0 = g_rays, i0 = g_insides;
    /* the spacing: about NAV_AIR_TARGET points over the ground map's area, from its lowest floor to the grid's top */
    lo[0] = lo[1] = lo[2] = NAV_FAR, hi[0] = hi[1] = hi[2] = -NAV_FAR;
    for (n = 0; n < g_fcount; n++) {
        if (g_skip[n]) continue;
        for (i = 0; i < 3; i++) {
            if (g_fpos[n][i] < lo[i]) lo[i] = g_fpos[n][i];
            if (g_fpos[n][i] > hi[i]) hi[i] = g_fpos[n][i];
        }
        any = 1;
    }
    if (!any) lo[0] = grid->min.x, lo[1] = grid->min.y, lo[2] = grid->min.z, hi[0] = grid->max.x, hi[2] = grid->max.z;
    vol = (hi[0] - lo[0]) * (grid->max.y - lo[1]) * (hi[2] - lo[2]) / (f32)NAV_AIR_TARGET;
    s = g_p.fly_r * 2.0f;
    while (s * s * s < vol) s *= 1.05f;
    for (tries = 0; tries < 6; tries++, s *= 1.3f) { /* the spacing grows when the flood does not fit */
        lattice_fit(&l, s, 0);
        g_fcount = g_ecount = 0;
        for (i = 0; i < g_world->locator_count; i++) { /* a little above each locator */
            const Vec3 *loc = &g_world->locators[i].pos;
            f32 p[3];
            p[0] = loc->x, p[1] = loc->y + g_p.fly_r * 2.0f, p[2] = loc->z;
            n = lattice_cell(&l, p);
            air_node(n, p);
        }
        for (i = 0; i < g_teleCount; i++) { /* and a little above where each teleport lands */
            f32 p[3];
            p[0] = g_tele[i].dest[0], p[1] = g_tele[i].dest[1] + g_p.fly_r * 2.0f, p[2] = g_tele[i].dest[2];
            n = lattice_cell(&l, p);
            air_node(n, p);
        }
        for (n = 0; n < g_fcount; n++) {
            for (d = 0; d < 6; d++) {
                f32 p[3];
                int cell, b;
                if (g_ftried[n] & (1 << d)) continue;
                cell = lattice_step(&l, g_fcell[n], d, p);
                if (cell < 0) continue;
                if ((b = air_node(cell, p)) < 0) { /* shut (a wall): the cell past it, for an opening in a thick wall */
                    cell = lattice_step(&l, cell, d, p);
                    if (cell >= 0 && (b = air_node(cell, p)) >= 0 && air_clear(NULL, g_fpos[n], g_fpos[b])) {
                        fine_edge(n, b, d);
                    }
                    continue;
                }
                g_ftried[b] |= (unsigned char)(1 << (d ^ 1));
                if (air_clear(NULL, g_fpos[n], g_fpos[b])) fine_edge(n, b, d);
            }
        }
        if (g_fcount < NAV_FINE_MAX) break;
    }
    g_p.air_fine = l.s;
    air_lift(&l);
    g = fine_graph();
    drop_small(&g, NAV_AIR_MIN, st);
    thin_layer(NAV_AIR, &g, l.s, st->kept);
    link_teleports(NAV_AIR);
    st->rays = g_rays - r0, st->insides = g_insides - i0, st->ms = now_ms() - t0;
}

/* ---- Routes ---- */

#define NAV_SNAP 12       /* map nodes tried when joining a point to the map */
#define NAV_ROUTE_MAX 64  /* route points a search keeps */

/* The nearest few map nodes to p, nearest first, into best: the ones snap tries. Returns how many. */
static int snap_list(const NavMap *m, const float *p, int *best)
{
    int count = 0, i, j;
    f32 d[NAV_SNAP] = {0};
    for (i = 0; i < m->nodes; i++) {
        f32 di;
        if (m->tele[i] >= 0) continue; /* a node a teleport zone holds: a vehicle reaching it is sent on */
        di = nav_dist(p, m->pos[i]);
        if (count < NAV_SNAP) {
            count++;
        } else if (di >= d[NAV_SNAP - 1]) {
            continue;
        }
        for (j = count - 1; j > 0 && d[j - 1] > di; j--) d[j] = d[j - 1], best[j] = best[j - 1];
        d[j] = di, best[j] = i;
    }
    return count;
}

/* One snap test of a node against p: pass 0 the layer's own test (from p to the node, or toward: from the node to
 * p), pass 1 a single ray at the vehicle's middle. */
static int snap_test(int layer, const NavMap *m, const float *p, int node, int toward, int pass)
{
    f32 lift = layer == NAV_GROUND ? g_p.car_h * 0.5f : 0.0f;
    const float *a = toward ? m->pos[node] : p, *b = toward ? p : m->pos[node];
    return pass == 0 ? layer_clear(layer)(NULL, a, b) : !ray_xyz(a[0], a[1] + lift, a[2], b[0], b[1] + lift, b[2], NULL);
}

/* The node of the map nearest p that the layer's test reaches from p (or, toward, from the node to p), of the
 * nearest few; failing that, the nearest a single ray at the vehicle's middle reaches; failing that, in the air, the
 * nearest (an aircraft close to a wall or the ground, or a goal on the ground: the feelers steer the first leg).
 * -1 if none. */
static int snap(int layer, const NavMap *m, const float *p, int toward)
{
    int best[NAV_SNAP] = {0}, count = snap_list(m, p, best), i, pass;
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < count; i++) {
            if (snap_test(layer, m, p, best[i], toward, pass)) return best[i];
        }
    }
    return layer == NAV_AIR && count > 0 ? best[0] : -1;
}

/* ---- Teleport links and narrow ways (the bake's, once each layer is thinned) ---- */

static void oneway_add(NavMap *m, int a, int b)
{
    if (a < 0 || b < 0 || a == b) return;
    if (m->oneway == NAV_ONEWAY_MAX) {
        m->overflow++;
        return;
    }
    m->odrop[m->oneway] = 0;
    m->oa[m->oneway] = a, m->ob[m->oneway++] = b;
}

/* 1 when a -> b is one of the map's drop links. */
static int is_drop(const NavMap *m, int a, int b)
{
    int k;
    for (k = 0; k < m->oneway; k++) {
        if (m->odrop[k] && m->oa[k] == a && m->ob[k] == b) return 1;
    }
    return 0;
}

/* 1 when a vehicle going straight from a to b passes through a teleport zone between them (sampled every half car
 * width, or every aircraft radius). */
static int tele_crossed(int layer, const float *a, const float *b)
{
    f32 d = nav_dist(a, b), s = layer == NAV_GROUND ? g_p.car_w * 0.5f : g_p.fly_r;
    int n = (int)(d / s) + 1, i;
    for (i = 1; i < n; i++) {
        f32 t = (f32)i / (f32)n, p[3];
        p[0] = a[0] + (b[0] - a[0]) * t, p[1] = a[1] + (b[1] - a[1]) * t, p[2] = a[2] + (b[2] - a[2]) * t;
        if (tele_hit(layer, p) >= 0) return 1;
    }
    return 0;
}

/* The node a vehicle a teleport put at p drives to: on the ground the nearest the layer's own test reaches (never a
 * node below a loft that a single ray would see), in the air as snap finds it. -1 if none. */
static int tele_land(int layer, const NavMap *m, const float *p)
{
    int best[NAV_SNAP] = {0}, count, i;
    if (layer != NAV_GROUND) return snap(layer, m, p, 0);
    count = snap_list(m, p, best);
    for (i = 0; i < count; i++) {
        if (snap_test(layer, m, p, best[i], 0, 0)) return best[i];
    }
    return -1;
}

/* The layer's map with its teleports: a node a zone holds keeps its links in (made one-way) and gets one out to where
 * the zone lands; a link between two such nodes, or one crossing a zone, goes (a vehicle on it is sent elsewhere);
 * each zone gets an entry node, the floor under its middle (in the air its middle), linked one way from up to three
 * of the nearest nodes the layer's test reaches it from. Without teleports the map stays as it was. */
static void link_teleports(int layer)
{
    static int s_fill[NAV_NODE_MAX];
    NavMap *m = &g_maps[layer];
    NavClearFn clear = layer_clear(layer);
    int i, k, t, kept = 0;
    if (g_teleCount == 0) return;
    for (i = 0; i < m->nodes; i++) m->tele[i] = tele_hit(layer, m->pos[i]);
    for (k = 0; k < m->links; k++) {
        int a = m->la[k], b = m->lb[k];
        if (m->tele[a] >= 0 && m->tele[b] >= 0) continue;
        if (m->tele[a] >= 0) {
            oneway_add(m, b, a);
            continue;
        }
        if (m->tele[b] >= 0) {
            oneway_add(m, a, b);
            continue;
        }
        if (tele_crossed(layer, m->pos[a], m->pos[b])) continue;
        m->la[kept] = a, m->lb[kept++] = b;
    }
    m->links = kept;
    for (t = 0; t < g_teleCount; t++) {
        NavTele *z = &g_tele[t];
        float p[3], q[3];
        int cand[NAV_SNAP] = {0}, count, e = -1, land, joined = 0, ok = 1;
        z->entry[layer] = z->land[layer] = z->from[layer] = -1;
        to_floor(layer, z->dest, p);
        if ((land = tele_land(layer, m, p)) < 0) continue;
        z->land[layer] = land;
        for (k = 0; k < 3; k++) q[k] = (z->box.lo[k] + z->box.hi[k]) * 0.5f;
        if (layer == NAV_GROUND) {
            f32 y = q[1];
            ok = floor_at(q[0], q[2], z->box.hi[1], z->box.lo[1] - g_p.car_h, &y);
            q[1] = y;
        } else {
            ok = !inside(q[0], q[1], q[2]);
        }
        if (ok && tele_hit(layer, q) == t && (e = map_node(m, q)) >= 0) {
            m->tele[e] = t;
            count = snap_list(m, q, cand);
            for (i = 0; i < count && joined < 3; i++) {
                if (!clear(NULL, m->pos[cand[i]], q)) continue;
                oneway_add(m, cand[i], e);
                if (joined++ == 0) z->from[layer] = cand[i];
            }
            if (joined == 0) {
                m->tele[e] = -1, m->nodes--; /* nothing reaches it: no entry */
            } else {
                z->entry[layer] = e;
            }
        }
        for (i = 0; i < m->nodes; i++) {
            if (m->tele[i] == t) oneway_add(m, i, land);
        }
    }
    nav_csr(m->nodes, (const float (*)[3])m->pos, m->la, m->lb, m->links, m->oa, m->ob, m->oneway, m->first, m->to,
            m->len, s_fill);
}

/* How far the floor goes from (x, y, z) along the level unit (sx, sz): probed every 0.3 of a car width out to NAV_WIDE
 * widths, each probe a floor within a step (plus the slope over the run) of y. A wall at half the car's height closes
 * the side safely (no drop there): the full NAV_WIDE. */
static f32 side_room(f32 x, f32 y, f32 z, f32 sx, f32 sz)
{
    f32 max = g_p.car_w * NAV_WIDE, h = y + g_p.car_h * 0.5f, wall = NAV_FAR, room = 0.0f, fy;
    Vec3 hit;
    int k;
    if (ray_xyz(x, h, z, x + sx * max, h, z + sz * max, &hit)) {
        wall = nav_sqrt((hit.x - x) * (hit.x - x) + (hit.z - z) * (hit.z - z));
    }
    for (k = 1; k <= 5; k++) {
        f32 o = g_p.car_w * NAV_WIDE * (f32)k / 5.0f, rise = g_p.step + o * g_p.slope;
        if (o >= wall) return max;
        if (!floor_at(x + sx * o, z + sz * o, y + rise, y - rise, &fy)) return room;
        room = o;
    }
    return max;
}

/* A ground link's free width between drops: the narrowest of the widths across it at its middle (and at its
 * quarters when it is longer than two cars). NAV_FAR when no sample found the floor. */
static f32 link_width(const float *a, const float *b)
{
    f32 dx = b[0] - a[0], dz = b[2] - a[2], run = nav_sqrt(dx * dx + dz * dz), best = NAV_FAR, sx, sz;
    f32 rise = g_p.step + run * 0.5f * g_p.slope;
    int s, samples = run < g_p.car_w * 2.0f ? 1 : 3;
    if (run <= 0.0f) return NAV_FAR;
    sx = -dz / run, sz = dx / run;
    for (s = 0; s < samples; s++) {
        f32 t = samples == 1 ? 0.5f : 0.25f * (f32)(s + 1), x = a[0] + dx * t, z = a[2] + dz * t;
        f32 ey = a[1] + (b[1] - a[1]) * t, y, w;
        if (!floor_at(x, z, ey + rise + g_p.car_h * 0.5f, ey - rise - g_p.car_h * 0.1f, &y)) continue;
        w = side_room(x, y, z, sx, sz) + side_room(x, y, z, -sx, -sz);
        if (w < best) best = w;
    }
    return best;
}

/* Every ground link's width; each node keeps its narrowest link's. */
static void measure_widths(void)
{
    NavMap *m = &g_maps[NAV_GROUND];
    int k;
    g_narrowLinks = 0;
    for (k = 0; k < m->links; k++) {
        int a = m->la[k], b = m->lb[k];
        f32 w = link_width(m->pos[a], m->pos[b]);
        if (w < m->width[a]) m->width[a] = w;
        if (w < m->width[b]) m->width[b] = w;
        if (w < BATTLE_NAV_NARROW * g_p.car_w) g_narrowLinks++;
    }
}

/* The map's parts joined by its two-way links: comp[n] for each node. Returns how many. */
static int two_way_parts(const NavMap *m, int *comp)
{
    static int s_first[NAV_NODE_MAX + 1], s_to[2 * NAV_LINK_MAX], s_fill[NAV_NODE_MAX];
    static float s_len[2 * NAV_LINK_MAX];
    NavGraph g;
    if (m->nodes == 0) return 0;
    nav_csr(m->nodes, (const float (*)[3])m->pos, m->la, m->lb, m->links, NULL, NULL, 0, s_first, s_to, s_len, s_fill);
    g.count = m->nodes, g.pos = (const float (*)[3])m->pos, g.first = s_first, g.to = s_to, g.len = s_len;
    return nav_components(&g, NULL, comp, g_scratch);
}

static int g_drops, g_dropParts, g_raisedParts; /* the log's: drops made; parts given one; parts but the biggest */

/* The ground map's drops (see the top). From each node with a drop beside one of its links, along each of eight
 * directions: the edge is the first floor probe (every half car width, out to three) with no floor within a step and
 * the slope; the drop's foot three quarters of a car past it, the floor there at least half a car's height and at
 * most NAV_DROP_CARS car heights lower, with nothing in the way at half the car's height from the top, room for the
 * car and no teleport zone. The foot joins the nearest node of another part that the ground test reaches from it; the
 * drop is kept when fewer than NAV_DROP_PAIR join those two parts, none with its top within NAV_DROP_APART car widths,
 * one per top. */
static void link_drops(void)
{
    static const f32 k_dir[8][2] = {{1.0f, 0.0f},   {0.7071f, 0.7071f},   {0.0f, 1.0f},  {-0.7071f, 0.7071f},
                                    {-1.0f, 0.0f}, {-0.7071f, -0.7071f}, {0.0f, -1.0f}, {0.7071f, -0.7071f}};
    static int s_comp[NAV_NODE_MAX], s_size[NAV_NODE_MAX], s_fill[NAV_NODE_MAX];
    static int s_top[NAV_ONEWAY_MAX], s_from[NAV_ONEWAY_MAX], s_to[NAV_ONEWAY_MAX];
    static char s_down[NAV_NODE_MAX];
    NavMap *m = &g_maps[NAV_GROUND];
    f32 w = g_p.car_w, h = g_p.car_h * 0.5f, near_edge = 2.0f * NAV_WIDE * g_p.car_w, limit = g_p.car_h * NAV_DROP_CARS;
    int nodes = m->nodes, parts = two_way_parts(m, s_comp), made = 0, biggest = 0, full = 0, a, d, k, i;
    g_drops = g_dropParts = 0;
    g_raisedParts = parts > 0 ? parts - 1 : 0;
    for (i = 0; i < parts; i++) s_size[i] = 0, s_down[i] = 0;
    for (i = 0; i < nodes; i++) s_size[s_comp[i]]++;
    for (i = 1; i < parts; i++) {
        if (s_size[i] > s_size[biggest]) biggest = i;
    }
    for (a = 0; a < nodes && !full; a++) {
        if (m->tele[a] >= 0 || !(m->width[a] < near_edge)) continue; /* no drop beside its links */
        for (d = 0; d < 8 && !full; d++) {
            f32 sx = k_dir[d][0], sz = k_dir[d][1], x = m->pos[a][0], y = m->pos[a][1], z = m->pos[a][2], o = 0.0f;
            f32 fy, ly = 0.0f, foot[3], run, wl;
            int cand[NAV_SNAP] = {0}, count, b = -1, e = -1, same, links;
            for (k = 1; k <= 6 && o == 0.0f; k++) {
                f32 t = w * 0.5f * (f32)k, rise = g_p.step + t * g_p.slope;
                if (!floor_at(x + sx * t, z + sz * t, y + rise, y - rise, &fy)) o = t;
            }
            if (o == 0.0f) continue;
            run = o + 0.75f * w;
            foot[0] = x + sx * run, foot[2] = z + sz * run;
            if (ray_xyz(x, y + h, z, foot[0], y + h, foot[2], NULL)) continue;
            if (!floor_at(foot[0], foot[2], y + g_p.step + run * g_p.slope, y - limit, &ly) || y - ly < h) continue;
            foot[1] = ly;
            if (!ground_fits(foot[0], ly, foot[2]) || tele_hit(NAV_GROUND, foot) >= 0) continue;
            count = snap_list(m, foot, cand);
            for (i = 0; i < count && b < 0; i++) {
                if (s_comp[cand[i]] != s_comp[a] && ground_way(foot, m->pos[cand[i]], 1)) b = cand[i];
            }
            if (b < 0) continue;
            for (i = 0, same = 0; i < made; i++) {
                if (s_from[i] != s_comp[a] || s_to[i] != s_comp[b]) continue;
                if (++same >= NAV_DROP_PAIR || nav_dist(m->pos[s_top[i]], m->pos[a]) < NAV_DROP_APART * w) break;
            }
            if (i < made) continue;
            if (made == NAV_ONEWAY_MAX || m->oneway == NAV_ONEWAY_MAX || (e = map_node(m, foot)) < 0) {
                full = 1;
                break;
            }
            links = m->links;
            map_link(m, e, b);
            if (m->links == links) { /* no room for its link: no drop */
                m->nodes--;
                full = 1;
                break;
            }
            wl = link_width(foot, m->pos[b]);
            if (wl < m->width[e]) m->width[e] = wl;
            if (wl < m->width[b]) m->width[b] = wl;
            if (wl < BATTLE_NAV_NARROW * g_p.car_w) g_narrowLinks++;
            s_comp[e] = s_comp[b];
            oneway_add(m, a, e);
            m->odrop[m->oneway - 1] = 1;
            s_top[made] = a, s_from[made] = s_comp[a], s_to[made++] = s_comp[b];
            if (s_comp[a] != biggest && !s_down[s_comp[a]]) s_down[s_comp[a]] = 1, g_dropParts++;
            g_drops++;
            break; /* one drop from each top */
        }
    }
    if (g_drops > 0) {
        nav_csr(m->nodes, (const float (*)[3])m->pos, m->la, m->lb, m->links, m->oa, m->ob, m->oneway, m->first, m->to,
                m->len, s_fill);
    }
}

/* ---- Route searches, a step at a time ----
 * A route search is snap (from), snap (toward the goal), A* over the map, then string pulling: from each point on to
 * the furthest later one the layer's test reaches. Its cost is the collision tests, one per step here, so a search
 * can stop once it has spent a budget of body ray casts and go on where it was at the next call: the bots plan at
 * most about a budget's worth per game tick, however long the route (a whole search in one tick was up to ~6 ms).
 * The budget counts casts, never time, so the bots stay the same from run to run. */
enum { JOB_DONE, JOB_SNAP_FROM, JOB_SNAP_TO, JOB_PULL };

typedef struct PathJob {
    int phase, layer, bake, result;        /* result: points kept, -1 for no route (once phase is JOB_DONE) */
    float from[3], to[3];
    int cand[NAV_SNAP], count, pass, i, a; /* snapping: candidates, pass and candidate tried next; a: from's node */
    int n, k, j, kept;                     /* pulling: points, the one kept last, the one tried next, kept so far */
    float pts[NAV_NODE_MAX + 2][3];
    int pnode[NAV_NODE_MAX + 2];           /* each point's map node (the first and last: the nodes they snapped to) */
    char pdrop[NAV_NODE_MAX + 2];          /* 1: from the point on to the next is a drop link */
    float out[NAV_ROUTE_MAX][3];
    float outw[NAV_ROUTE_MAX];             /* the narrowest node width on the way to each point kept */
    int outt[NAV_ROUTE_MAX];               /* 1: the point kept is a teleport's entry */
    int outd[NAV_ROUTE_MAX];               /* 1: the point kept is a drop's foot (the way to it drives off an edge) */
} PathJob;

static PathJob g_job;      /* the bots' search */
static PathJob g_checkJob; /* the dump's path check */
static int g_jobNodes[NAV_NODE_MAX];

/* The furthest point string pulling may reach from point k: the next one that must be kept (a narrow node, so the
 * route keeps to the map's measured links there, a teleport's entry or a drop's top), else the last. From an entry
 * only the point after it, where the zone sends the vehicle; from a drop's top only its foot. */
static int pull_limit(const PathJob *j, const NavMap *m, int k)
{
    int i;
    if (k > 0 && k < j->n - 1 && (m->tele[j->pnode[k]] >= 0 || j->pdrop[k])) return k + 1;
    for (i = k + 1; i < j->n - 1; i++) {
        int p = j->pnode[i];
        if (m->tele[p] >= 0 || j->pdrop[i] || m->width[p] < BATTLE_NAV_NARROW * g_p.car_w) return i;
    }
    return j->n - 1;
}

static void job_begin(PathJob *j, int layer, const float *from, const float *to)
{
    const NavMap *m = &g_maps[layer];
    j->layer = layer, j->bake = g_bakes, j->result = -1;
    j->from[0] = from[0], j->from[1] = from[1], j->from[2] = from[2];
    j->to[0] = to[0], j->to[1] = to[1], j->to[2] = to[2];
    j->phase = m->nodes == 0 ? JOB_DONE : JOB_SNAP_FROM;
    if (j->phase != JOB_DONE) j->count = snap_list(m, j->from, j->cand), j->pass = j->i = 0;
}

/* One step of a search. Returns 1 when it made a collision test. */
static int job_step(PathJob *j)
{
    const NavMap *m = &g_maps[j->layer];
    if (j->phase == JOB_SNAP_FROM || j->phase == JOB_SNAP_TO) {
        int toward = j->phase == JOB_SNAP_TO, node, n, i;
        if (snap_test(j->layer, m, toward ? j->to : j->from, j->cand[j->i], toward, j->pass)) {
            node = j->cand[j->i];
        } else {
            if (++j->i == j->count) j->i = 0, j->pass++;
            if (j->pass < 2) return 1;
            node = j->layer == NAV_AIR && j->count > 0 ? j->cand[0] : -1;
        }
        if (node < 0) {
            j->phase = JOB_DONE;
        } else if (!toward) {
            j->a = node, j->phase = JOB_SNAP_TO, j->count = snap_list(m, j->to, j->cand), j->pass = j->i = 0;
        } else if ((n = nav_astar(m, j->a, node, g_jobNodes, NAV_NODE_MAX)) < 0) {
            j->phase = JOB_DONE;
        } else {
            j->pts[0][0] = j->from[0], j->pts[0][1] = j->from[1], j->pts[0][2] = j->from[2];
            j->pnode[0] = j->a;
            for (i = 0; i < n; i++) {
                const float *q = m->pos[g_jobNodes[i]];
                j->pts[i + 1][0] = q[0], j->pts[i + 1][1] = q[1], j->pts[i + 1][2] = q[2];
                j->pnode[i + 1] = g_jobNodes[i];
            }
            j->pts[n + 1][0] = j->to[0], j->pts[n + 1][1] = j->to[1], j->pts[n + 1][2] = j->to[2];
            j->pnode[n + 1] = node;
            for (i = 0; i <= n + 1; i++) { /* the route's nodes are points 1..n */
                j->pdrop[i] = (char)(i > 0 && i < n && is_drop(m, j->pnode[i], j->pnode[i + 1]));
            }
            j->n = n + 2, j->k = 0, j->kept = 0, j->phase = JOB_PULL;
            j->j = pull_limit(j, m, 0);
        }
        return 1;
    }
    if (j->phase == JOB_PULL) {
        int tested = 0;
        if (j->k >= j->n - 1) {
            j->result = j->kept, j->phase = JOB_DONE;
            return 0;
        }
        if (j->j > j->k + 1) {
            tested = 1;
            if (!layer_clear(j->layer)(NULL, j->pts[j->k], j->pts[j->j])) {
                j->j--;
                return 1;
            }
        }
        if (j->kept == NAV_ROUTE_MAX) {
            j->result = -1, j->phase = JOB_DONE;
            return tested;
        }
        j->out[j->kept][0] = j->pts[j->j][0], j->out[j->kept][1] = j->pts[j->j][1], j->out[j->kept][2] = j->pts[j->j][2];
        {
            float w = NAV_FAR;
            int i;
            for (i = j->k; i <= j->j; i++) {
                if (j->pnode[i] >= 0 && m->width[j->pnode[i]] < w) w = m->width[j->pnode[i]];
            }
            j->outw[j->kept] = w;
            j->outt[j->kept] = j->j < j->n - 1 && m->tele[j->pnode[j->j]] >= 0;
            j->outd[j->kept] = j->j == j->k + 1 && j->pdrop[j->k];
        }
        j->kept++;
        j->k = j->j, j->j = pull_limit(j, m, j->k);
        return tested;
    }
    return 0;
}

/* Steps until done, or until budget casts are spent (after at least one test). */
static void job_run(PathJob *j, u32 budget)
{
    u32 c0 = g_casts;
    int tested = 0;
    while (j->phase != JOB_DONE) {
        if (tested && g_casts - c0 >= budget) return;
        tested |= job_step(j);
    }
}

/* The finished search's route into out (at most max points): how many, or -1. */
static int job_result(const PathJob *j, float (*out)[3], int max)
{
    int i;
    if (j->result < 0 || j->result > max) return -1;
    for (i = 0; i < j->result; i++) out[i][0] = j->out[i][0], out[i][1] = j->out[i][1], out[i][2] = j->out[i][2];
    return j->result;
}

/* A whole search at once (the dump's path check). */
static int find_path(int layer, const float *from, const float *to, float (*out)[3], int max)
{
    job_begin(&g_checkJob, layer, from, to);
    job_run(&g_checkJob, 0xffffffffu);
    return job_result(&g_checkJob, out, max);
}

/* A ground point dropped onto the floor under it (within a few car heights); unchanged when there is none. */
static void to_floor(int layer, const float *p, float *out)
{
    SpatialGrid *grid = g_world->mem.grid;
    f32 y;
    out[0] = p[0], out[1] = p[1], out[2] = p[2];
    if (layer == NAV_GROUND && floor_at(p[0], p[2], p[1] + g_p.car_h * 0.5f, grid->min.y, &y) &&
        p[1] - y < g_p.car_h * 6.0f) {
        out[1] = y;
    }
}

/* Which parts each part reaches through the one-way links (bit from * NAV_NODE_MAX + to; a part reaching itself is
 * not stored). */
static unsigned char g_reach[NAV_LAYERS][NAV_NODE_MAX * NAV_NODE_MAX / 8];

static int part_reaches(int layer, int from, int to)
{
    int bit;
    if (from < 0 || to < 0 || from >= g_parts[layer] || to >= g_parts[layer]) return 0;
    if (from == to) return 1;
    bit = from * NAV_NODE_MAX + to;
    return (g_reach[layer][bit >> 3] >> (bit & 7)) & 1;
}

static void part_reach(int l)
{
    static int s_queue[NAV_NODE_MAX];
    static char s_seen[NAV_NODE_MAX];
    const NavMap *m = &g_maps[l];
    int p, i, k;
    for (i = 0; i < (int)sizeof g_reach[l]; i++) g_reach[l][i] = 0;
    for (p = 0; p < g_parts[l]; p++) {
        int head = 0, tail = 0, source = 0;
        for (k = 0; k < m->oneway && !source; k++) source = g_mapPart[l][m->oa[k]] == p;
        if (!source) continue;
        for (i = 0; i < g_parts[l]; i++) s_seen[i] = 0;
        s_seen[p] = 1, s_queue[tail++] = p;
        while (head < tail) {
            int q = s_queue[head++];
            for (k = 0; k < m->oneway; k++) {
                int r, bit;
                if (g_mapPart[l][m->oa[k]] != q || s_seen[r = g_mapPart[l][m->ob[k]]]) continue;
                s_seen[r] = 1, s_queue[tail++] = r;
                bit = p * NAV_NODE_MAX + r;
                g_reach[l][bit >> 3] |= (unsigned char)(1 << (bit & 7));
            }
        }
    }
}

/* Each map's connected parts, for the bots: which part a node is in, and how many nodes each part has. Parts are
 * joined by the two-way links; a teleport's one-way links join them one way only (part_reach). */
static void map_parts(void)
{
    int l, i;
    for (l = 0; l < NAV_LAYERS; l++) {
        const NavMap *m = &g_maps[l];
        g_parts[l] = two_way_parts(m, g_mapPart[l]);
        g_mainPart[l] = -1;
        for (i = 0; i < g_parts[l]; i++) g_partNodes[l][i] = 0;
        for (i = 0; i < m->nodes; i++) g_partNodes[l][g_mapPart[l][i]]++;
        for (i = 0; i < g_parts[l]; i++) {
            if (g_mainPart[l] < 0 || g_partNodes[l][i] > g_partNodes[l][g_mainPart[l]]) g_mainPart[l] = i;
        }
        part_reach(l);
    }
}

void BattleNav_PathBegin(int layer, const float from[3], const float to[3])
{
    FpuSave saved;
    float a[3], b[3];
    g_job.phase = JOB_DONE, g_job.result = -1, g_job.bake = g_bakes;
    if (!g_ready || layer < 0 || layer >= NAV_LAYERS) return;
    fpu_save(&saved);
    to_floor(layer, from, a);
    to_floor(layer, to, b);
    job_begin(&g_job, layer, a, b);
    fpu_restore(&saved);
}

int BattleNav_PathWork(unsigned budget, float (*out)[3], int max)
{
    FpuSave saved;
    if (!g_ready || g_job.bake != g_bakes) return -1;
    if (g_job.phase != JOB_DONE) {
        fpu_save(&saved);
        job_run(&g_job, budget);
        fpu_restore(&saved);
        if (g_job.phase != JOB_DONE) return -2;
    }
    return job_result(&g_job, out, max);
}

int BattleNav_PathInfo(float *width, int *tele, int *drop, int max)
{
    int i;
    if (!g_ready || g_job.bake != g_bakes || g_job.phase != JOB_DONE || g_job.result < 0 || g_job.result > max) return -1;
    for (i = 0; i < g_job.result; i++) width[i] = g_job.outw[i], tele[i] = g_job.outt[i], drop[i] = g_job.outd[i];
    return g_job.result;
}

unsigned BattleNav_Casts(void) { return g_casts; }

double BattleNav_Ms(void) { return now_ms(); }

int BattleNav_Ray(const float a[3], const float b[3], float hit[3])
{
    FpuSave saved;
    Vec3 va, vb, h;
    int r;
    if (!g_ready) return 0;
    fpu_save(&saved);
    va.x = a[0], va.y = a[1], va.z = a[2], vb.x = b[0], vb.y = b[1], vb.z = b[2];
    r = ray(&va, &vb, &h);
    if (r && hit != NULL) hit[0] = h.x, hit[1] = h.y, hit[2] = h.z;
    fpu_restore(&saved);
    return r;
}

int BattleNav_FloorAhead(const float pos[3], const float dir[3], float ahead, float side)
{
    FpuSave saved;
    f32 y0, fy, h, rise, dx = dir[0], dz = dir[2], l = nav_sqrt(dir[0] * dir[0] + dir[2] * dir[2]), bx, bz;
    int bits = 0, k;
    if (!g_ready || l <= 0.0f) return -1;
    dx /= l, dz /= l;
    fpu_save(&saved);
    if (!floor_at(pos[0], pos[2], pos[1] + g_p.car_h, pos[1] - g_p.car_h * 2.0f, &y0)) {
        fpu_restore(&saved);
        return -1; /* in the air: nothing to feel for */
    }
    h = y0 + g_p.car_h * 0.5f;
    rise = g_p.step + ahead * g_p.slope;
    bx = pos[0] + dx * ahead, bz = pos[2] + dz * ahead;
    for (k = 0; k < 3; k++) {
        f32 o = k == 0 ? side : k == 1 ? 0.0f : -side, x = bx - dz * o, z = bz + dx * o;
        if (ray_xyz(pos[0], h, pos[2], x, h, z, NULL) || floor_at(x, z, y0 + g_p.car_h, y0 - rise, &fy)) bits |= 1 << k;
    }
    fpu_restore(&saved);
    return bits;
}

int BattleNav_Part(int layer, const float p[3])
{
    FpuSave saved;
    float a[3];
    int n;
    if (!g_ready || layer < 0 || layer >= NAV_LAYERS || g_maps[layer].nodes == 0) return -1;
    fpu_save(&saved);
    to_floor(layer, p, a);
    n = snap(layer, &g_maps[layer], a, 0);
    fpu_restore(&saved);
    return n < 0 ? -1 : g_mapPart[layer][n];
}

int BattleNav_MainPart(int layer) { return g_ready && layer >= 0 && layer < NAV_LAYERS ? g_mainPart[layer] : -1; }

int BattleNav_Reaches(int layer, int from, int to)
{
    return g_ready && layer >= 0 && layer < NAV_LAYERS ? part_reaches(layer, from, to) : 0;
}

int BattleNav_PartNodes(int layer, int part)
{
    if (!g_ready || layer < 0 || layer >= NAV_LAYERS || part < 0 || part >= g_parts[layer]) return 0;
    return g_partNodes[layer][part];
}

int BattleNav_NodeCount(int layer) { return g_ready && layer >= 0 && layer < NAV_LAYERS ? g_maps[layer].nodes : 0; }

int BattleNav_Node(int layer, int i, float out[3])
{
    if (!g_ready || layer < 0 || layer >= NAV_LAYERS || i < 0 || i >= g_maps[layer].nodes) return -1;
    out[0] = g_maps[layer].pos[i][0], out[1] = g_maps[layer].pos[i][1], out[2] = g_maps[layer].pos[i][2];
    return g_maps[layer].tele[i] >= 0 ? -1 : g_mapPart[layer][i]; /* a node a teleport zone holds is never a goal */
}

float BattleNav_Size(int layer) { return layer == NAV_GROUND ? g_p.car_w : g_p.fly_r; }

int BattleNav_Bakes(void) { return g_bakes; }

/* The path check (dump only): random start and goal points on the fine nodes of the layer's biggest part, each
 * routed whole by the bots' route search; the first few routes go in the dump. */
static void check_paths(int layer, FILE *f)
{
    static float s_route[64][3];
    LayerStats *st = &g_stats[layer];
    u32 seed = 12345u + (u32)layer * 777u;
    int k, kept = 0, n, i, main_part = -1, main_size = 0;
    double t0 = now_ms();
    st->check_pairs = st->check_reached = 0;
    for (n = 0; n < g_fcount; n++) g_scratch[n] = 0;
    for (n = 0; n < g_fcount; n++) {
        if (!g_skip[n] && ++g_scratch[g_comp[n]] > main_size) main_size = g_scratch[g_comp[n]], main_part = g_comp[n];
    }
    for (n = 0; n < g_fcount; n++) {
        if (!g_skip[n] && g_comp[n] == main_part) g_fill[kept++] = n;
    }
    for (k = 0; k < NAV_CHECK_PAIRS && kept > 0; k++) {
        int a, b;
        seed = seed * 1103515245u + 12345u;
        a = g_fill[(seed >> 8) % (u32)kept];
        seed = seed * 1103515245u + 12345u;
        b = g_fill[(seed >> 8) % (u32)kept];
        n = find_path(layer, g_fpos[a], g_fpos[b], s_route, 64);
        st->check_pairs++;
        if (n > 0) st->check_reached++;
        if (k < NAV_CHECK_SHOWN) {
            fprintf(f, "path %d %d %d %.2f %.2f %.2f", layer, k, n, g_fpos[a][0], g_fpos[a][1], g_fpos[a][2]);
            for (i = 0; i < n; i++) fprintf(f, " %.2f %.2f %.2f", s_route[i][0], s_route[i][1], s_route[i][2]);
            fprintf(f, " to %.2f %.2f %.2f\n", g_fpos[b][0], g_fpos[b][1], g_fpos[b][2]);
        }
    }
    st->check_ms = now_ms() - t0;
}

/* ---- Dump ---- */

/* A box or hull shape's eight corners, for the plots and check_nav.py (a turned wall's footprint is not its box). */
static void dump_corners(FILE *f, u32 id, const Vec3 *pos, const BodyShape *s)
{
    const ShapeBody *sb = SHAPE_BODY(s);
    int i;
    if (s->type != BODY_SHAPE_BOX && s->type != BODY_SHAPE_HULL) return;
    fprintf(f, "corners %u", (unsigned)id);
    for (i = 0; i < 8; i++) {
        f32 x, y, z;
        if (s->type == BODY_SHAPE_BOX) {
            const BoxBody *b = &sb->box;
            f32 a = (i & 1) ? b->half_size.x : -b->half_size.x, c = (i & 2) ? b->half_size.y : -b->half_size.y;
            f32 e = (i & 4) ? b->half_size.z : -b->half_size.z;
            x = b->center.x + b->axes.row[0].x * a + b->axes.row[1].x * c + b->axes.row[2].x * e;
            y = b->center.y + b->axes.row[0].y * a + b->axes.row[1].y * c + b->axes.row[2].y * e;
            z = b->center.z + b->axes.row[0].z * a + b->axes.row[1].z * c + b->axes.row[2].z * e;
        } else {
            x = sb->hull.corners[i].x, y = sb->hull.corners[i].y, z = sb->hull.corners[i].z;
        }
        fprintf(f, " %.2f %.2f %.2f", pos->x + x, pos->y + y, pos->z + z);
    }
    fprintf(f, "\n");
}

static void dump_statics(FILE *f)
{
    s32 i;
    int bodies = 0, no_ray = 0, idle = 0, moving = 0;
    for (i = 0; i < WORLD_ENTITY_COUNT(g_world); i++) {
        Entity *e = g_world->entities[i];
        const BodyShape *shapes[64];
        RigidBody *body;
        Box3 all;
        int n, j;
        if (e == NULL || !solid(e) && (e->desc == NULL || e->desc->kind != ENTITY_KIND_STATIC)) continue; /* and targets */
        bodies++;
        body = e->body;
        if ((e->state_flags & (ENTITY_STATE_HALTED | ENTITY_STATE_ACTIVE)) != ENTITY_STATE_ACTIVE) idle++;
        if (e->kind_fn != Entity_FrameKind5Static) moving++; /* moves or animates (a door, say): baked where it stood */
        if (body == NULL || body->shapes == NULL || body->model == NULL) {
            no_ray++;
            fprintf(f, "static %u noray active=%d\n", (unsigned)e->value_84, (int)((e->state_flags & ENTITY_STATE_ACTIVE) != 0));
            continue;
        }
        n = shape_list(body, shapes, 64);
        box_empty(&all);
        for (j = 0; j < n; j++) {
            Box3 b;
            box_empty(&b);
            box_shape(&b, shapes[j], NULL);
            box_shape(&all, shapes[j], NULL);
            fprintf(f, "shape %u %d %.2f %.2f %.2f %.2f %.2f %.2f\n", (unsigned)e->value_84, (int)shapes[j]->type,
                    body->xform.pos.x + b.lo[0], body->xform.pos.y + b.lo[1], body->xform.pos.z + b.lo[2],
                    body->xform.pos.x + b.hi[0], body->xform.pos.y + b.hi[1], body->xform.pos.z + b.hi[2]);
            dump_corners(f, e->value_84, &body->xform.pos, shapes[j]);
        }
        fprintf(f, "static %u box active=%d moves=%d shapes=%d %.2f %.2f %.2f %.2f %.2f %.2f\n", (unsigned)e->value_84,
                (int)((e->state_flags & ENTITY_STATE_ACTIVE) != 0), (int)(e->kind_fn != Entity_FrameKind5Static), n, body->xform.pos.x + all.lo[0],
                body->xform.pos.y + all.lo[1], body->xform.pos.z + all.lo[2], body->xform.pos.x + all.hi[0],
                body->xform.pos.y + all.hi[1], body->xform.pos.z + all.hi[2]);
    }
    fprintf(f, "statics %d no_ray_data %d inactive %d moving %d\n", bodies, no_ray, idle, moving);
}

static void dump_layer(FILE *f, int layer, const char *name)
{
    const NavMap *m = &g_maps[layer];
    const LayerStats *st = &g_stats[layer];
    NavGraph g = map_graph(m);
    int parts, biggest = 0, i, p;
    parts = nav_components(&g, NULL, g_comp, g_scratch);
    for (p = 0; p < parts; p++) g_fill[p] = 0;
    for (i = 0; i < m->nodes; i++) g_fill[g_comp[i]]++;
    for (p = 0; p < parts; p++) {
        if (g_fill[p] > biggest) biggest = g_fill[p];
    }
    fprintf(f, "layer %d %s nodes %d links %d seeds %d overflow %d components %d biggest %d fine %d fine_links %d "
               "fine_kept %d fine_parts %d fine_biggest %d fine_small_parts %d rays %u inside_tests %u ms %.2f thin_ms %.2f "
               "check_pairs %d check_reached %d check_ms %.2f\n",
            layer, name, m->nodes, m->links, m->seeds, m->overflow, parts, biggest, st->fine, st->fine_links, st->kept,
            st->parts, st->biggest, st->small_parts, (unsigned)st->rays, (unsigned)st->insides, st->ms, st->thin_ms, st->check_pairs,
            st->check_reached, st->check_ms);
    for (i = 0; i < m->nodes; i++) {
        fprintf(f, "node %d %d %.2f %.2f %.2f %d\n", layer, i, m->pos[i][0], m->pos[i][1], m->pos[i][2], g_comp[i]);
    }
    for (i = 0; i < m->links; i++) fprintf(f, "link %d %d %d\n", layer, m->la[i], m->lb[i]);
    for (i = 0; i < m->oneway; i++) fprintf(f, "oneway %d %d %d\n", layer, m->oa[i], m->ob[i]);
    for (i = 0; i < m->oneway; i++) {
        if (m->odrop[i]) fprintf(f, "drop %d %d %d\n", layer, m->oa[i], m->ob[i]);
    }
    for (i = 0; i < m->nodes; i++) {
        if (m->width[i] < NAV_FAR) fprintf(f, "width %d %d %.1f\n", layer, i, m->width[i]);
    }
}

static void dump_open(const char *dir, FILE **f)
{
    char path[512];
    snprintf(path, sizeof path, "%s\\arena%d.txt", dir, (int)g_sceneNumber);
    if (fopen_s(f, path, "w") != 0) *f = NULL;
    if (*f == NULL) port_log("battle-nav: cannot write %s\n", path);
}

/* ---- The wrapper ---- */

static void bake(void)
{
    SpatialGrid *grid = g_world->mem.grid;
    const char *dir = host_arg("--battle-nav-dump");
    FpuSave saved;
    FILE *f = NULL;
    double t0;
    int i;
    if (grid == NULL) return;
    fpu_save(&saved);
    t0 = now_ms();
    g_rays = g_insides = 0;
    measure_vehicles(g_sizes);
    /* kind 10 sets the ground sizes; the larger of kinds 11 and 12 the air ones. Without one, a grid cell's tenth */
    g_p.car_w = g_sizes[0].size[0] > 0.0f ? g_sizes[0].size[0] : grid->cell_len.x * 0.1f;
    g_p.car_h = g_sizes[0].size[1] > 0.0f ? g_sizes[0].size[1] : grid->cell_len.y * 0.1f;
    g_p.step = g_p.car_h * 0.3f;
    g_p.slope = 0.7f; /* 35 degrees */
    g_p.fly_r = 0.0f;
    for (i = 1; i < 3; i++) {
        f32 r = (g_sizes[i].size[0] > g_sizes[i].size[2] ? g_sizes[i].size[0] : g_sizes[i].size[2]) * 0.5f;
        if (r > g_p.fly_r) g_p.fly_r = r;
    }
    if (g_p.fly_r <= 0.0f) g_p.fly_r = g_p.car_w;
    gather_teleports();
    bake_ground();
    if (dir != NULL) dump_open(dir, &f);
    if (f != NULL) check_paths(NAV_GROUND, f);
    bake_air();
    if (f != NULL) check_paths(NAV_AIR, f);
    map_parts();
    g_ready = 1;
    g_bakes++;
    if (f != NULL) {
        fprintf(f, "arena %d scene %s\n", (int)g_sceneNumber, g_scenePath);
        fprintf(f, "grid min %.2f %.2f %.2f max %.2f %.2f %.2f cell %.2f %.2f %.2f dims %d %d %d\n", grid->min.x,
                grid->min.y, grid->min.z, grid->max.x, grid->max.y, grid->max.z, grid->cell_len.x, grid->cell_len.y,
                grid->cell_len.z, (int)grid->dim_x, (int)grid->dim_y, (int)grid->dim_z);
        for (i = 0; i < 3; i++) {
            fprintf(f, "vehicle kind %d units %d measured %d width %.2f height %.2f length %.2f\n", 10 + i,
                    g_sizes[i].units, g_sizes[i].measured, g_sizes[i].size[0], g_sizes[i].size[1], g_sizes[i].size[2]);
        }
        fprintf(f, "params car_w %.2f car_h %.2f step %.2f slope %.2f fine %.2f fly_r %.2f air_fine %.2f\n", g_p.car_w,
                g_p.car_h, g_p.step, g_p.slope, g_p.fine, g_p.fly_r, g_p.air_fine);
        fprintf(f, "bake rays %u inside_tests %u ms %.2f\n", (unsigned)g_rays, (unsigned)g_insides,
                g_stats[NAV_GROUND].ms + g_stats[NAV_AIR].ms);
        for (i = 0; i < g_world->locator_count; i++) {
            const Vec3 *p = &g_world->locators[i].pos;
            fprintf(f, "locator %d %.2f %.2f %.2f\n", i + 1, p->x, p->y, p->z);
        }
        dump_statics(f);
        for (i = 0; i < g_teleCount; i++) {
            const NavTele *z = &g_tele[i];
            fprintf(f, "teleport %d zone %d box %.2f %.2f %.2f %.2f %.2f %.2f dest %.2f %.2f %.2f entry %d %d land %d %d\n", i,
                    (int)z->zone->id, z->box.lo[0], z->box.lo[1], z->box.lo[2], z->box.hi[0], z->box.hi[1], z->box.hi[2],
                    z->dest[0], z->dest[1], z->dest[2], z->entry[NAV_GROUND], z->entry[NAV_AIR], z->land[NAV_GROUND],
                    z->land[NAV_AIR]);
        }
        dump_layer(f, NAV_GROUND, "ground");
        dump_layer(f, NAV_AIR, "air");
        fclose(f);
    }
    game_log_line("battle-nav: arena %d ground %d nodes %d links, air %d nodes %d links, %u rays, %.0f ms",
                  (int)g_sceneNumber, g_maps[NAV_GROUND].nodes, g_maps[NAV_GROUND].links, g_maps[NAV_AIR].nodes,
                  g_maps[NAV_AIR].links, (unsigned)(g_stats[NAV_GROUND].rays + g_stats[NAV_AIR].rays),
                  g_stats[NAV_GROUND].ms + g_stats[NAV_AIR].ms);
    {
        int linked[NAV_LAYERS] = {0, 0}, l;
        for (i = 0; i < g_teleCount; i++) {
            for (l = 0; l < NAV_LAYERS; l++) linked[l] += g_tele[i].entry[l] >= 0 && g_tele[i].land[l] >= 0;
        }
        game_log_line("battle-nav: arena %d teleports %d zones %d mapped, ground %d linked %d one-way, air %d linked %d "
                      "one-way; ground links %d narrow of %d",
                      (int)g_sceneNumber, g_teleZones, g_teleCount, linked[NAV_GROUND], g_maps[NAV_GROUND].oneway,
                      linked[NAV_AIR], g_maps[NAV_AIR].oneway, g_narrowLinks, g_maps[NAV_GROUND].links);
        for (i = 0; i < g_teleCount; i++) { /* lands-main: in the ground map's main part; back: from there to its way in */
            const NavTele *z = &g_tele[i];
            int land = z->land[NAV_GROUND] >= 0 ? g_mapPart[NAV_GROUND][z->land[NAV_GROUND]] : -1;
            int from = z->from[NAV_GROUND] >= 0 ? g_mapPart[NAV_GROUND][z->from[NAV_GROUND]] : -1;
            game_log_line("battle-nav: arena %d teleport %d zone %d at %.0f %.0f %.0f to %.0f %.0f %.0f ground %d "
                          "lands-main %d back %d air %d",
                          (int)g_sceneNumber, i, (int)z->zone->id, (z->box.lo[0] + z->box.hi[0]) * 0.5f,
                          (z->box.lo[1] + z->box.hi[1]) * 0.5f, (z->box.lo[2] + z->box.hi[2]) * 0.5f, z->dest[0],
                          z->dest[1], z->dest[2], z->entry[NAV_GROUND] >= 0 && land >= 0,
                          land >= 0 && land == g_mainPart[NAV_GROUND], part_reaches(NAV_GROUND, land, from),
                          z->entry[NAV_AIR] >= 0 && z->land[NAV_AIR] >= 0);
        }
        game_log_line("battle-nav: arena %d drops %d, raised ground parts with a way down %d of %d (a drop falls at most "
                      "%.0f, %.0f car heights: the game's code has no fall damage)",
                      (int)g_sceneNumber, g_drops, g_dropParts, g_raisedParts, g_p.car_h * NAV_DROP_CARS, NAV_DROP_CARS);
    }
    port_log("battle-nav: arena %d built in %.1f ms (with the dump's path check)\n", (int)g_sceneNumber, now_ms() - t0);
    fpu_restore(&saved);
}

void BattleNav_Request(void) { g_requested = 1; }

int BattleNav_Ready(void) { return g_ready; }

void BattleNav_ScriptsStartAll(void)
{
    Scripts_StartAll();
    BattleAi_ArenaStart(); /* counts only: the boss streaks see a new arena */
    g_ready = 0;
    if (g_world == &g_levelWorld && g_sceneIsGroup9 != 0 &&
        (g_requested || BattleAi_Count() > 0 || host_arg("--battle-nav-dump") != NULL)) {
        bake();
    }
}
