#include "game.h"

/* Tests a pair of bodies for contact and, when they touch, resolves the contact. Returns 1 if they touched. */
u32 RigidBody_CollidePair(Contact *c, RigidBody *a, RigidBody *b)
{
    if (RigidBody_FindContact(c, a, b) == 0u) {
        return 0u;
    }

    Contact_ResolveBodies(c, a, b);
    return 1u;
}
