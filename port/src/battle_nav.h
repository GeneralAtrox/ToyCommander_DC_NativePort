/* Toy Commander's battle arenas: route maps for computer opponents (battle_nav.c). */
#ifndef BATTLE_NAV_H
#define BATTLE_NAV_H

enum { NAV_GROUND, NAV_AIR, NAV_LAYERS }; /* ground: kind-10 cars and tanks; air: kind-11 planes, kind-12 helicopters */

void BattleNav_ScriptsStartAll(void); /* wraps Scripts_StartAll (8c0431de): in a battle arena, builds the maps */
void BattleNav_Request(void);         /* a bot option: build the maps of every arena from now on */
int BattleNav_Ready(void);            /* 1 once this arena's maps are built */
int BattleNav_Bakes(void);            /* maps built so far: a new value is a new arena */

/* A route from one point to another on a layer, string-pulled: the points to steer through, the last one `to`.
 * Ground points are dropped onto the floor under them first. One search at a time, done in steps: PathBegin starts
 * it (dropping one under way), and each PathWork call goes on with it until it has spent about `budget` body ray
 * casts (at least one test), then returns -2 while it is under way, -1 when there is no route (or none started, or
 * the arena changed), else how many points it wrote to out (at most max). */
void BattleNav_PathBegin(int layer, const float from[3], const float to[3]);
int BattleNav_PathWork(unsigned budget, float (*out)[3], int max);
unsigned BattleNav_Casts(void); /* body ray casts so far: a deterministic measure of the maps' work */
double BattleNav_Ms(void);      /* the host's clock in ms: for profiling only, never a decision */

/* 1 when the segment a..b enters the arena's solid scenery (the game's own grid rays, with no game state changed),
 * the point in hit when given. */
int BattleNav_Ray(const float a[3], const float b[3], float hit[3]);

/* The connected part of a layer's map that a point joins (ground points dropped onto the floor), -1 for none; the
 * part with the most nodes; a part's node count; the map's nodes (BattleNav_Node returns the node's part). */
int BattleNav_Part(int layer, const float p[3]);
int BattleNav_MainPart(int layer);
int BattleNav_PartNodes(int layer, int part);
int BattleNav_NodeCount(int layer);
int BattleNav_Node(int layer, int i, float out[3]);
float BattleNav_Size(int layer); /* ground: a car's width; air: an aircraft's radius */

/* The emulated SH-4 registers the game's code keeps state in, saved and put back around native work that calls it. */
typedef struct BattleNavRegs {
    unsigned int fr[16], xf[16], gs[7], ro[4];
} BattleNavRegs;
void BattleNav_SaveRegs(BattleNavRegs *s);
void BattleNav_RestoreRegs(const BattleNavRegs *s);

#endif
