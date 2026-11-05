/* Toy Commander's battle arenas: route maps for computer opponents (.work/battle-ai/DESIGN.md, "Navigation in
 * detail"). The game has no path finding, so when an arena (scene group 9) loads, this builds two maps from the
 * game's own collision, the same way every time, and ships no file:
 *
 *   ground  for kind-10 cars and tanks: rays down on a lattice find each floor under a point (a table and the floor
 *           under it are two), a ray up and two inside tests check the vehicle's height fits, four short rays its
 *           width; neighbours link when the step between them, sampled half way, is one a car climbs.
 *   air     for kind-11 planes and kind-12 helicopters: lattice points pushed clear of every surface by the
 *           aircraft's radius, linked where a tube of five parallel rays is clear.
 *
 * Each layer is then thinned to a few hundred nodes: clusters grown over the fine graph, their centres linked where
 * the layer's own test passes along the straight line, else through doorway points string-pulled from the fine path.
 * Spacings and clearances come from the arena's own vehicle bodies (the units of every lobby choice are in it).
 *
 * The rays are the game's: Grid_WalkRayCells over the world's grid and RigidBody_CastRay on each body, against the
 * solid scenery only (kind-5 static bodies that are active, as the game's own ray callbacks test them). The callback
 * here keeps its own list of bodies tested, so grid->stamp and every entity's grid_stamp are never touched. The ray
 * code keeps vectors in the emulated FPU registers (VecAcc_*, XMTRX), so they are saved before and put back after.
 *
 * Built only with --battle-nav-dump DIR (which writes DIR\arenaN.txt: the maps, the static bodies' boxes, the
 * locators and a path check) or once a bot option calls BattleNav_Request. Otherwise the wrapper only calls
 * Scripts_StartAll, and the game is unchanged. Wired in through game.json "wrap" (Scripts_StartAll, 8c0431de), which
 * Level_Begin calls once the grid holds the arena. */
#include "game.h"
#include "platform.h"
#include "game_log.h"
#include "battle_nav.h"

#define NAV_FINE_MAX 65536    /* fine lattice nodes of one layer */
#define NAV_EDGE_MAX 262144   /* fine links of one layer */
#define NAV_COLS_MAX 40000    /* ground lattice columns (the spacing grows to fit) */
#define NAV_AIR_CELLS 12000   /* air lattice points tried (the spacing grows to fit) */
#define NAV_LEVELS 8          /* floors found under one ground point */
#define NAV_NODE_MAX 1024     /* thinned nodes of one layer */
#define NAV_LINK_MAX 8192
#define NAV_SEED_TARGET 240   /* clusters wanted per layer: with doorway points, a few hundred nodes */
#define NAV_GROUND_MIN 12     /* fine nodes: smaller ground patches (a shelf, a wall top) are left out */
#define NAV_AIR_MIN 8
#define NAV_SEEN 32           /* bodies one ray remembers having tested */
#define NAV_FAR 3.0e38f
#define NAV_CHECK_PAIRS 200   /* path check: random start and goal points per layer */
#define NAV_CHECK_SHOWN 20    /* of which the dump keeps the routes */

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
    float pos[NAV_NODE_MAX][3];
    int la[NAV_LINK_MAX], lb[NAV_LINK_MAX];
    int first[NAV_NODE_MAX + 1], to[2 * NAV_LINK_MAX];
    float len[2 * NAV_LINK_MAX];
} NavMap;

static float nav_sqrt(float x) { return x > 0.0f ? sh4_fsqrt_rm(x) : 0.0f; }

static float nav_dist(const float *a, const float *b)
{
    float dx = a[0] - b[0], dy = a[1] - b[1], dz = a[2] - b[2];
    return nav_sqrt(dx * dx + dy * dy + dz * dz);
}

/* Links as adjacency lists (first/to/len), from count nodes and edges pairs. fill: count ints of scratch. */
static void nav_csr(int count, const float (*pos)[3], const int *ea, const int *eb, int edges, int *first, int *to,
                    float *len, int *fill)
{
    int i;
    for (i = 0; i <= count; i++) first[i] = 0;
    for (i = 0; i < edges; i++) first[ea[i] + 1]++, first[eb[i] + 1]++;
    for (i = 0; i < count; i++) first[i + 1] += first[i], fill[i] = first[i];
    for (i = 0; i < edges; i++) {
        float d = nav_dist(pos[ea[i]], pos[eb[i]]);
        to[fill[ea[i]]] = eb[i], len[fill[ea[i]]++] = d;
        to[fill[eb[i]]] = ea[i], len[fill[eb[i]]++] = d;
    }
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
    m->nodes = m->links = m->overflow = 0;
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
    nav_csr(m->nodes, (const float (*)[3])m->pos, m->la, m->lb, m->links, m->first, m->to, m->len, fill);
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

typedef struct FpuSave {
    u32 fr[16], xf[16], gs[7], ro[4];
} FpuSave;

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

__declspec(dllimport) int __stdcall QueryPerformanceCounter(long long *count);
__declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long *freq);

static double now_ms(void)
{
    long long t, f;
    QueryPerformanceCounter(&t);
    QueryPerformanceFrequency(&f);
    return (double)t * 1000.0 / (double)f;
}

static u32 g_rays, g_insides;

/* Solid scenery: a kind-5 static body a game ray would test (active, not halted). */
static int solid(const Entity *e)
{
    return e->desc != NULL && e->desc->kind == ENTITY_KIND_STATIC && e->body != NULL &&
           (e->state_flags & (ENTITY_STATE_HALTED | ENTITY_STATE_ACTIVE)) == ENTITY_STATE_ACTIVE;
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
        for (i = 0; i < r->seen_count && r->seen[i] != e; i++) {
        }
        if (i < r->seen_count) continue;
        if (r->seen_count < NAV_SEEN) r->seen[r->seen_count++] = e;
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
    double ms;
    int check_pairs, check_reached;
    double check_ms;
} LayerStats;

static NavParams g_p;
static KindSize g_sizes[3];
static NavMap g_maps[NAV_LAYERS];
static LayerStats g_stats[NAV_LAYERS];
static int g_ready, g_requested;

/* The fine graph of the layer being built. */
static float g_fpos[NAV_FINE_MAX][3];
static unsigned char g_fflag[NAV_FINE_MAX]; /* air: 1 when something is above */
static int g_fcount;
static int g_ea[NAV_EDGE_MAX], g_eb[NAV_EDGE_MAX], g_ecount;
static int g_first[NAV_FINE_MAX + 1], g_to[2 * NAV_EDGE_MAX], g_fill[NAV_FINE_MAX];
static float g_len[2 * NAV_EDGE_MAX];
static char g_skip[NAV_FINE_MAX], g_covered[NAV_FINE_MAX];
static int g_comp[NAV_FINE_MAX], g_owner[NAV_FINE_MAX], g_scratch[NAV_FINE_MAX], g_seeds[NAV_NODE_MAX];
static int g_colFirst[NAV_COLS_MAX], g_colCount[NAV_COLS_MAX];
static int g_airNode[NAV_AIR_CELLS];

static int fine_node(f32 x, f32 y, f32 z)
{
    if (g_fcount == NAV_FINE_MAX) return -1;
    g_fpos[g_fcount][0] = x, g_fpos[g_fcount][1] = y, g_fpos[g_fcount][2] = z;
    g_fflag[g_fcount] = 0;
    return g_fcount++;
}

static void fine_edge(int a, int b)
{
    if (g_ecount < NAV_EDGE_MAX) g_ea[g_ecount] = a, g_eb[g_ecount++] = b;
}

static NavGraph fine_graph(void)
{
    NavGraph g;
    nav_csr(g_fcount, (const float (*)[3])g_fpos, g_ea, g_eb, g_ecount, g_first, g_to, g_len, g_fill);
    g.count = g_fcount, g.pos = (const float (*)[3])g_fpos, g.first = g_first, g.to = g_to, g.len = g_len;
    return g;
}

/* A car fits standing on the floor at (x, y, z): nothing solid at its feet or middle, nothing above within its
 * height, nothing within half its width at its middle. */
static int ground_fits(f32 x, f32 y, f32 z)
{
    f32 foot = y + g_p.car_h * 0.05f, mid = y + g_p.car_h * 0.5f, r = g_p.car_w * 0.5f;
    if (inside(x, foot, z) || inside(x, mid, z)) return 0;
    if (ray_xyz(x, foot, z, x, y + g_p.car_h, z, NULL)) return 0;
    return !ray_xyz(x, mid, z, x + r, mid, z, NULL) && !ray_xyz(x, mid, z, x - r, mid, z, NULL) &&
           !ray_xyz(x, mid, z, x, mid, z + r, NULL) && !ray_xyz(x, mid, z, x, mid, z - r, NULL);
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

/* Leaves out the fine nodes of parts smaller than min; fills the layer's part counts. */
static void drop_small(const NavGraph *g, int min, LayerStats *st)
{
    int parts = nav_components(g, NULL, g_comp, g_scratch), n, p;
    for (p = 0; p < parts; p++) g_fill[p] = 0;
    for (n = 0; n < g->count; n++) g_fill[g_comp[n]]++;
    st->kept = st->parts = st->biggest = st->small_parts = 0;
    for (p = 0; p < parts; p++) {
        if (g_fill[p] < min) {
            st->small_parts++;
        } else {
            st->parts++;
            st->kept += g_fill[p];
            if (g_fill[p] > st->biggest) st->biggest = g_fill[p];
        }
    }
    for (n = 0; n < g->count; n++) g_skip[n] = (char)(g_fill[g_comp[n]] < min);
}

/* Thins the fine graph into the layer's map, the cluster size grown until the centres fit. */
static void thin_layer(int layer, const NavGraph *g, f32 spacing)
{
    f32 radius = spacing * 3.0f;
    int seeds = -1, tries;
    for (tries = 0; tries < 40; tries++, radius *= 1.2f) {
        seeds = nav_seed(g, g_skip, radius, g_seeds, NAV_SEED_TARGET, g_covered);
        if (seeds >= 0) break;
    }
    if (seeds < 0) seeds = 0;
    nav_thin(g, g_skip, g_seeds, seeds, layer_clear(layer), NULL, &g_maps[layer], g_owner, g_scratch, g_fill);
}

static void bake_ground(void)
{
    SpatialGrid *grid = g_world->mem.grid;
    LayerStats *st = &g_stats[NAV_GROUND];
    f32 sx = grid->max.x - grid->min.x, sz = grid->max.z - grid->min.z, s = g_p.car_w * 0.5f;
    f32 top = grid->max.y - grid->cell_len.y * 0.25f, bottom = grid->min.y + grid->cell_len.y * 0.01f;
    f32 eps = g_p.car_h * 0.02f, rise, half;
    int nx, nz, ix, iz, wall_ray;
    NavGraph g;
    double t0 = now_ms();
    u32 r0 = g_rays, i0 = g_insides;
    if (s <= 0.0f) s = 1.0f;
    while ((sx / s) * (sz / s) > (f32)NAV_COLS_MAX) s *= 1.05f;
    g_p.fine = s;
    wall_ray = s > g_p.car_w * 0.505f; /* two nodes further apart than half a car could stand either side of a wall */
    rise = g_p.step + s * g_p.slope, half = g_p.step + s * 0.5f * g_p.slope;
    nx = (int)(sx / s), nz = (int)(sz / s);
    if (nx < 1) nx = 1;
    if (nz < 1) nz = 1;
    g_fcount = g_ecount = 0;
    for (iz = 0; iz < nz; iz++) {
        for (ix = 0; ix < nx; ix++) {
            int col = iz * nx + ix, lv;
            f32 x = grid->min.x + ((f32)ix + 0.5f) * s, z = grid->min.z + ((f32)iz + 0.5f) * s, from = top, y;
            g_colFirst[col] = g_fcount, g_colCount[col] = 0;
            for (lv = 0; lv < NAV_LEVELS && from > bottom && floor_at(x, z, from, bottom, &y); lv++) {
                if (ground_fits(x, y, z) && fine_node(x, y, z) >= 0) g_colCount[col]++;
                from = y - eps;
            }
        }
    }
    /* links to the next column in x and in z: the floor there nearest in height, if the step half way is one */
    for (iz = 0; iz < nz; iz++) {
        for (ix = 0; ix < nx; ix++) {
            int col = iz * nx + ix, k, side;
            for (k = 0; k < g_colCount[col]; k++) {
                int a = g_colFirst[col] + k;
                for (side = 0; side < 2; side++) {
                    int other = side == 0 ? (ix + 1 < nx ? col + 1 : -1) : (iz + 1 < nz ? col + nx : -1), j, b = -1;
                    f32 best = NAV_FAR, ya = g_fpos[a][1], yb, ym, mx, mz;
                    if (other < 0) continue;
                    for (j = 0; j < g_colCount[other]; j++) {
                        f32 d = g_fpos[g_colFirst[other] + j][1] - ya;
                        if (d < 0.0f) d = -d;
                        if (d < best) best = d, b = g_colFirst[other] + j;
                    }
                    if (b < 0 || best > rise) continue;
                    yb = g_fpos[b][1];
                    mx = (g_fpos[a][0] + g_fpos[b][0]) * 0.5f, mz = (g_fpos[a][2] + g_fpos[b][2]) * 0.5f;
                    if (!floor_at(mx, mz, (ya > yb ? ya : yb) + g_p.car_h * 0.5f, (ya < yb ? ya : yb) - half - eps, &ym)) {
                        continue;
                    }
                    if (ym - ya > half || ya - ym > half || ym - yb > half || yb - ym > half) continue;
                    if (wall_ray && ray_xyz(g_fpos[a][0], ya + g_p.car_h * 0.5f, g_fpos[a][2], g_fpos[b][0],
                                            yb + g_p.car_h * 0.5f, g_fpos[b][2], NULL)) {
                        continue;
                    }
                    fine_edge(a, b);
                }
            }
        }
    }
    g = fine_graph();
    st->fine = g_fcount, st->fine_links = g_ecount;
    drop_small(&g, NAV_GROUND_MIN, st);
    thin_layer(NAV_GROUND, &g, s);
    st->rays = g_rays - r0, st->insides = g_insides - i0, st->ms = now_ms() - t0;
}

/* An open point for an aircraft: not inside anything, and pushed until nothing is within its radius along the six
 * axes. 1 when it ends clear, with p moved. */
static int air_point(f32 *p)
{
    static const f32 k_dirs[6][3] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
    f32 r = g_p.fly_r;
    int pass, i;
    for (pass = 0; pass < 3; pass++) {
        f32 push[3] = {0.0f, 0.0f, 0.0f};
        int blocked = 0;
        if (inside(p[0], p[1], p[2])) return 0;
        for (i = 0; i < 6; i++) {
            Vec3 hit;
            const f32 *d = k_dirs[i];
            if (ray_xyz(p[0], p[1], p[2], p[0] + d[0] * r, p[1] + d[1] * r, p[2] + d[2] * r, &hit)) {
                f32 gap = (hit.x - p[0]) * d[0] + (hit.y - p[1]) * d[1] + (hit.z - p[2]) * d[2];
                f32 move = (r - gap) * 1.05f;
                push[0] -= d[0] * move, push[1] -= d[1] * move, push[2] -= d[2] * move;
                blocked = 1;
            }
        }
        if (!blocked) return 1;
        p[0] += push[0], p[1] += push[1], p[2] += push[2];
    }
    return 0;
}

static void bake_air(void)
{
    static const int k_next[13][3] = {{1, 0, 0},  {-1, 1, 0}, {0, 1, 0},  {1, 1, 0},  {-1, -1, 1}, {0, -1, 1}, {1, -1, 1},
                                      {-1, 0, 1}, {0, 0, 1},  {1, 0, 1},  {-1, 1, 1}, {0, 1, 1},   {1, 1, 1}};
    SpatialGrid *grid = g_world->mem.grid;
    LayerStats *st = &g_stats[NAV_AIR];
    f32 sx = grid->max.x - grid->min.x, sy = grid->max.y - grid->min.y, sz = grid->max.z - grid->min.z;
    f32 s = g_p.fly_r * 2.0f, bottom = grid->min.y + grid->cell_len.y * 0.01f, top = grid->max.y - grid->cell_len.y * 0.01f;
    int nx, ny, nz, ix, iy, iz, k;
    NavGraph g;
    double t0 = now_ms();
    u32 r0 = g_rays, i0 = g_insides;
    if (s <= 0.0f) s = 1.0f;
    while ((sx / s) * (sy / s) * (sz / s) > (f32)NAV_AIR_CELLS) s *= 1.05f;
    g_p.air_fine = s;
    nx = (int)(sx / s), ny = (int)(sy / s), nz = (int)(sz / s);
    if (nx < 1) nx = 1;
    if (ny < 1) ny = 1;
    if (nz < 1) nz = 1;
    g_fcount = g_ecount = 0;
    for (iy = 0; iy < ny; iy++) {
        for (iz = 0; iz < nz; iz++) {
            for (ix = 0; ix < nx; ix++) {
                int cell = (iy * nz + iz) * nx + ix, n;
                f32 p[3];
                p[0] = grid->min.x + ((f32)ix + 0.5f) * s;
                p[1] = grid->min.y + ((f32)iy + 0.5f) * s;
                p[2] = grid->min.z + ((f32)iz + 0.5f) * s;
                g_airNode[cell] = -1;
                if (!air_point(p)) continue;
                if (!ray_xyz(p[0], p[1], p[2], p[0], bottom, p[2], NULL)) continue; /* nothing below: outside */
                n = fine_node(p[0], p[1], p[2]);
                if (n < 0) continue;
                g_fflag[n] = (unsigned char)ray_xyz(p[0], p[1], p[2], p[0], top, p[2], NULL);
                g_airNode[cell] = n;
            }
        }
    }
    for (iy = 0; iy < ny; iy++) {
        for (iz = 0; iz < nz; iz++) {
            for (ix = 0; ix < nx; ix++) {
                int a = g_airNode[(iy * nz + iz) * nx + ix];
                if (a < 0) continue;
                for (k = 0; k < 13; k++) {
                    int jx = ix + k_next[k][0], jy = iy + k_next[k][1], jz = iz + k_next[k][2], b;
                    if (jx < 0 || jx >= nx || jy < 0 || jy >= ny || jz < 0 || jz >= nz) continue;
                    b = g_airNode[(jy * nz + jz) * nx + jx];
                    if (b >= 0 && air_clear(NULL, g_fpos[a], g_fpos[b])) fine_edge(a, b);
                }
            }
        }
    }
    g = fine_graph();
    st->fine = g_fcount, st->fine_links = g_ecount;
    drop_small(&g, NAV_AIR_MIN, st);
    thin_layer(NAV_AIR, &g, s);
    st->rays = g_rays - r0, st->insides = g_insides - i0, st->ms = now_ms() - t0;
}

/* ---- Routes ---- */

/* The node of the map nearest p that the layer's test reaches from p (of the 8 nearest); -1 if none. */
static int snap(int layer, const NavMap *m, const float *p, int toward)
{
    int best[8] = {0}, count = 0, i, j;
    f32 d[8] = {0};
    for (i = 0; i < m->nodes; i++) {
        f32 di = nav_dist(p, m->pos[i]);
        if (count < 8) {
            count++;
        } else if (di >= d[7]) {
            continue;
        }
        for (j = count - 1; j > 0 && d[j - 1] > di; j--) d[j] = d[j - 1], best[j] = best[j - 1];
        d[j] = di, best[j] = i;
    }
    for (i = 0; i < count; i++) {
        int ok = toward ? layer_clear(layer)(NULL, m->pos[best[i]], p) : layer_clear(layer)(NULL, p, m->pos[best[i]]);
        if (ok) return best[i];
    }
    return -1;
}

static int find_path(int layer, const float *from, const float *to, float (*out)[3], int max)
{
    static int s_nodes[NAV_NODE_MAX];
    static float s_pts[NAV_NODE_MAX + 2][3];
    const NavMap *m = &g_maps[layer];
    int a, b, n, i;
    if (m->nodes == 0) return -1;
    a = snap(layer, m, from, 0);
    b = snap(layer, m, to, 1);
    if (a < 0 || b < 0) return -1;
    n = nav_astar(m, a, b, s_nodes, NAV_NODE_MAX);
    if (n < 0) return -1;
    s_pts[0][0] = from[0], s_pts[0][1] = from[1], s_pts[0][2] = from[2];
    for (i = 0; i < n; i++) s_pts[i + 1][0] = m->pos[s_nodes[i]][0], s_pts[i + 1][1] = m->pos[s_nodes[i]][1], s_pts[i + 1][2] = m->pos[s_nodes[i]][2];
    s_pts[n + 1][0] = to[0], s_pts[n + 1][1] = to[1], s_pts[n + 1][2] = to[2];
    return nav_pull((const float (*)[3])s_pts, n + 2, layer_clear(layer), NULL, out, max);
}

int BattleNav_FindPath(int layer, const float from[3], const float to[3], float (*out)[3], int max)
{
    FpuSave saved;
    int n;
    if (!g_ready || layer < 0 || layer >= NAV_LAYERS) return -1;
    fpu_save(&saved);
    n = find_path(layer, from, to, out, max);
    fpu_restore(&saved);
    return n;
}

/* The path check (dump only): random start and goal points on the fine nodes of the layer's biggest part, each
 * routed by BattleNav_FindPath's code; the first few routes go in the dump. */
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

static void dump_statics(FILE *f)
{
    s32 i;
    int bodies = 0, no_ray = 0, idle = 0;
    for (i = 0; i < WORLD_ENTITY_COUNT(g_world); i++) {
        Entity *e = g_world->entities[i];
        const BodyShape *shapes[64];
        RigidBody *body;
        Box3 all;
        int n, j;
        if (e == NULL || e->desc == NULL || e->desc->kind != ENTITY_KIND_STATIC) continue;
        bodies++;
        body = e->body;
        if ((e->state_flags & (ENTITY_STATE_HALTED | ENTITY_STATE_ACTIVE)) != ENTITY_STATE_ACTIVE) idle++;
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
        }
        fprintf(f, "static %u box active=%d shapes=%d %.2f %.2f %.2f %.2f %.2f %.2f\n", (unsigned)e->value_84,
                (int)((e->state_flags & ENTITY_STATE_ACTIVE) != 0), n, body->xform.pos.x + all.lo[0],
                body->xform.pos.y + all.lo[1], body->xform.pos.z + all.lo[2], body->xform.pos.x + all.hi[0],
                body->xform.pos.y + all.hi[1], body->xform.pos.z + all.hi[2]);
    }
    fprintf(f, "statics %d no_ray_data %d inactive %d\n", bodies, no_ray, idle);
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
               "fine_kept %d fine_parts %d fine_biggest %d fine_small_parts %d rays %u inside_tests %u ms %.2f "
               "check_pairs %d check_reached %d check_ms %.2f\n",
            layer, name, m->nodes, m->links, m->seeds, m->overflow, parts, biggest, st->fine, st->fine_links, st->kept,
            st->parts, st->biggest, st->small_parts, (unsigned)st->rays, (unsigned)st->insides, st->ms, st->check_pairs,
            st->check_reached, st->check_ms);
    for (i = 0; i < m->nodes; i++) {
        fprintf(f, "node %d %d %.2f %.2f %.2f %d\n", layer, i, m->pos[i][0], m->pos[i][1], m->pos[i][2], g_comp[i]);
    }
    for (i = 0; i < m->links; i++) fprintf(f, "link %d %d %d\n", layer, m->la[i], m->lb[i]);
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
    bake_ground();
    if (dir != NULL) dump_open(dir, &f);
    if (f != NULL) check_paths(NAV_GROUND, f);
    bake_air();
    if (f != NULL) check_paths(NAV_AIR, f);
    g_ready = 1;
    if (f != NULL) {
        fprintf(f, "arena %d scene %s\n", (int)g_sceneNumber, g_loadedScenePath);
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
        dump_layer(f, NAV_GROUND, "ground");
        dump_layer(f, NAV_AIR, "air");
        fclose(f);
    }
    game_log_line("battle-nav: arena %d ground %d nodes %d links, air %d nodes %d links, %u rays, %.0f ms",
                  (int)g_sceneNumber, g_maps[NAV_GROUND].nodes, g_maps[NAV_GROUND].links, g_maps[NAV_AIR].nodes,
                  g_maps[NAV_AIR].links, (unsigned)(g_stats[NAV_GROUND].rays + g_stats[NAV_AIR].rays),
                  g_stats[NAV_GROUND].ms + g_stats[NAV_AIR].ms);
    port_log("battle-nav: arena %d built in %.1f ms (with the dump's path check)\n", (int)g_sceneNumber, now_ms() - t0);
    fpu_restore(&saved);
}

void BattleNav_Request(void) { g_requested = 1; }

int BattleNav_Ready(void) { return g_ready; }

void BattleNav_ScriptsStartAll(void)
{
    Scripts_StartAll();
    g_ready = 0;
    if (g_world == &g_levelWorld && g_sceneIsGroup9 != 0 && (g_requested || host_arg("--battle-nav-dump") != NULL)) {
        bake();
    }
}
