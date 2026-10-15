#include "game.h"

/* Moves the lit lights of g_lightList into view space, then leaves the view-space direction from the node
 * position to the origin in g_meshViewDir (normalised, or zero). */
void Lights_ToViewSpace(const MeshNode *node)
{
    Light *light;

    Xmtrx_LoadTransform(&g_viewTransform);

    for (light = g_lightList; light != NULL; light = light->next) {
        if ((light->flags & LIGHT_ON) != 0) {
            VecAcc_LoadColumn2(&light->xform.rot);
            VecAcc_TransformDir();
            VecAcc_Store(&light->view_dir);
            Xmtrx_TransformPoint(&light->view_pos, &light->xform.pos);
        }
    }

    VecAcc_Load(&node->xform.pos);
    VecAcc_TransformPoint();
    VecAcc_NormalizeOrZero();
    VecAcc_Store(&g_meshViewDir);
}
