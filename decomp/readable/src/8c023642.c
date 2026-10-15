#include "game.h"

/* Resets the menu's main model to a mesh at the origin and binds up to two animations. anim_a starts
 * playing; an id <= 0 leaves its slot alone. Nothing happens unless mesh_id > 0. */
void Menu_BindMainModel(s32 mesh_id, s32 anim_a_id, s32 anim_b_id)
{
    MeshNode *node = &g_menuMainModel.node.node;
    Mesh *mesh;
    void *anim;

    if (mesh_id <= 0) {
        return;
    }

    mesh = World_GetMesh(mesh_id);
    Mem_Zero(&g_menuMainModel, sizeof(MenuIconNode));
    Mat3_SetScale(&node->xform.rot, 1.0f);

    node->flags = 2u;
    node->mesh = mesh;
    node->xform.pos.x = 0.0f;
    node->xform.pos.y = 0.0f;
    node->xform.pos.z = 0.0f;

    if (anim_a_id > 0) {
        anim = World_GetAnim(anim_a_id);
        g_menuMainModel.anim_a = anim;
        Anim_Start(node, (LibAnimCtrl *)g_menuMainModel.ctrl, anim, g_gameTime);
    }

    if (anim_b_id > 0) {
        anim = World_GetAnim(anim_b_id);
        g_menuMainModel.anim_b = anim;
    }
}
