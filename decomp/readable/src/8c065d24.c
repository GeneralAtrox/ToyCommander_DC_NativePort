#include "game.h"

/* Resolves the texture and model ids held in an effect's parts, in place: each id is replaced by the pointer
 * its resolver returns. A part that resolves to 0 is reported to on_error and the walk stops with 0. */
s32 Effect_ResolveRefs(EffectDef *def, RefResolveFn tex_fn, void *tex_arg, RefResolveFn model_fn, void *model_arg, RefErrorFn on_error)
{
    s32 count;
    s32 index;
    u8 *cursor;

    count = def->count;
    if (count <= 0) {
        return 1;
    }
    cursor = (u8 *)def->parts;
    for (index = 0; index < count; index++) {
        EffectPart *part = (EffectPart *)cursor;

        if (part->type == EFFECT_PART_PLAIN) {
            cursor += sizeof(EffectPart);
            continue;
        }
        if (part->type != EFFECT_PART_TEXTURE && part->type != EFFECT_PART_TEXTURE_B && part->type != EFFECT_PART_MODEL) {
            /* Not a part type: the walk moves on one word only. */
            cursor += sizeof(u32);
            continue;
        }

        if (part->type == EFFECT_PART_MODEL) {
            part->desc.ref = model_fn(part->desc.ref, model_arg);
        } else {
            part->desc.ref = tex_fn(part->desc.ref, tex_arg);
        }
        if (part->desc.ref == 0) {
            if (on_error != NULL) {
                on_error(index, &part->desc);
            }
            return 0;
        }
        cursor += sizeof(EffectPart);
    }
    return 1;
}
