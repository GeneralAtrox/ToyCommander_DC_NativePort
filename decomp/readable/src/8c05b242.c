#include "game.h"

/* Moves the body's position along the contact normal by the penetration depth. */
void Contact_PushBody(const Contact *c, Transform *body)
{
    Vec3 offset;

    ContactVec_Scale(&offset, &c->normal, c->depth);
    ContactVec_AddTo(&body->pos, &offset);
}
