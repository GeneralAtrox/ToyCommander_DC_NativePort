#include "game.h"

/* EffectPart types that start an emitter; any other type ends the effect's part list. */
static int Effect_PartStartsEmitter(u32 type)
{
    return type == 1u || type == 2u || type == 4u || type == 5u;
}

/* Starts the parts of an effect definition in order, stopping at the first part that does not start an
 * emitter. Returns the last non-NULL emitter started, or NULL. */
FxEmitter *Effect_Spawn(const EffectDef *def, u32 unused_r5, const Transform *origin, const void *user_a, u32 user_b, u32 user_c, EffectPosFn pos_fn)
{
    const EffectPart *part;
    FxEmitter *emitter;
    FxEmitter *last;
    s32 part_count;
    s32 index;

    if (def == NULL) {
        return NULL;
    }

    last = NULL;
    part_count = def->count;
    for (index = 0; index < part_count; index++) {
        part = &def->parts[index];
        if (!Effect_PartStartsEmitter(part->type)) {
            break;
        }
        emitter = Effect_SpawnEmitter(&part->desc, unused_r5, origin, user_a, user_b, user_c, pos_fn);
        if (emitter != NULL) {
            last = emitter;
        }
    }
    return last;
}
