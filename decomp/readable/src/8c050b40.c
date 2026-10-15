#include "game.h"

/* Stores the blend weight in the animation control block of the node's data (word 0x934 of data_38). */
void Anim_SetBlendWeight(MeshNode *node, f32 weight)
{
    u8 *data;

    if (node == NULL) {
        return;
    }
    data = node->data_38;
    if (data == NULL) {
        return;
    }
    *(f32 *)(data + 0x934) = weight;
}
