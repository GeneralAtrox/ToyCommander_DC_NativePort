#include "game.h"

/* Resolves the texture and model references of an effect definition. */
void Ghq_ResolveEffect(EffectDef *def)
{
    Effect_ResolveRefs(def,
                       (RefResolveFn)Texture_Get, 0,
                       (RefResolveFn)World_GetMesh, 0,
                       (RefErrorFn)0);
}
