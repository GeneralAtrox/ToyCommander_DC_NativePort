#include "game.h"

/* The centre of an entity's body: its position, or with MESH_NODE_POS_SET the model offset moved by the body's
 * transform. */
void Entity_GetCenter(Vec3 *out, const Entity *e)
{
    RigidBody *body;
    Mesh *mesh;

    body = e->body;
    if (body->model == NULL) {
        return;
    }
    if ((body->node_flags & MESH_NODE_POS_SET) == 0) {
        *out = body->xform.pos;
        return;
    }
    Xmtrx_LoadTransform(&body->xform);
    mesh = (Mesh *)body->model;
    Xmtrx_TranslateNeg(&mesh->offset);
    Xmtrx_StoreTranslation(out);
}
