#include "game.h"

/* Resolves a contact between a body and a static body, if the two bodies touch. Returns 1 when a contact was
   found and resolved, 0 when there is none. */
u32 RigidBody_CollideStatic(Contact *c, RigidBody *body, RigidBody *other)
{
    if (RigidBody_FindContact(c, body, other) == 0u) {
        return 0u;
    }
    Contact_ResolveBody(c, body, other);
    return 1u;
}
