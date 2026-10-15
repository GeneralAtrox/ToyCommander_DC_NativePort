#include "game.h"

/* Clears a front-end icon, gives it identity rotation and the mesh, and flags it for culling. */
static void menu_init_icon(MenuIconNode *icon, Mesh *mesh)
{
    Mem_Zero(icon, (u32)sizeof(MenuIconNode));
    Mat3_SetScale(&icon->node.xform.rot, 1.0f);
    icon->node.flags = MESH_NODE_CULL;
    icon->node.mesh = mesh;
}

/* A static icon: its mesh, at the origin. */
static void bind_icon(MenuIconNode *icon, s32 mesh_id)
{
    Mesh *mesh = World_GetMesh(mesh_id);

    menu_init_icon(icon, mesh);
    icon->node.xform.pos.x = 0.0f;
    icon->node.xform.pos.y = 0.0f;
    icon->node.xform.pos.z = 0.0f;
}

/* The marker: its mesh, animated with the animation of menu actor A when there is one. */
static void bind_marker(s32 mesh_id)
{
    Mesh *mesh = World_GetMesh(mesh_id);
    MenuCtrlNode *marker = &g_menuMarkerNode;
    void *actor_anim;

    menu_init_icon(&marker->node, mesh);
    actor_anim = g_menuActors.anim_a;
    if (actor_anim != NULL) {
        Anim_Start(&marker->node.node, (LibAnimCtrl *)marker->ctrl, actor_anim, g_gameTime);
    }
}

/* Binds mesh_id to the front-end node of a menu slot. Ids <= 0 and unknown slots do nothing. */
void Menu_BindMesh(s32 mesh_id, s32 slot)
{
    if (mesh_id <= 0) {
        return;
    }

    if (slot == 1) {
        bind_icon(&g_helpModel.node, mesh_id);
    } else if (slot == 0x3c) {
        bind_marker(mesh_id);
    } else if (slot == 0x3d) {
        bind_icon(&g_menuVmuNode.node, mesh_id);
    } else if (slot >= 0x79 && slot <= 0x7c) {
        bind_icon(&g_menuChoiceNodes[slot - 0x79], mesh_id);
    } else if (slot == 0x80) {
        bind_icon(&g_menuResultNode, mesh_id);
    } else if (slot == 0x82) {
        bind_icon(&g_menuExtraModel.node, mesh_id);
    }
}
