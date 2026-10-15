#include "game.h"

/* Puts a viewport's camera back to its defaults: no watched entity, no lock, no attacker, no mount override,
 * the follow distance at VIEW_RESET_24C and no bump. */
void Viewport_ResetCamera(Viewport *vp)
{
    vp->value_08 = 0;
    vp->watched = NULL;
    vp->lock = 0;
    vp->attacker = NULL;
    *(u32 *)((u8 *)vp + 0x224) = 0;
    *(u32 *)((u8 *)vp + 0x228) = 0;
    *(u32 *)((u8 *)vp + 0x22c) = 0;
    *(u32 *)((u8 *)vp + 0x230) = 0;
    *(u32 *)((u8 *)vp + 0x238) = 0;
    *(u32 *)((u8 *)vp + 0x234) = 0;
    *(u32 *)((u8 *)vp + 0x1b4) = 0x000a0000u;
    *(u32 *)((u8 *)vp + 0x1b8) = 0;
    *(u32 *)((u8 *)vp + 0x1bc) = 0;
    vp->mount_override = 0;
    vp->value_240 = -1;
    *(u32 *)((u8 *)vp + 0x244) = 0;
    *(u32 *)((u8 *)vp + 0x248) = 0;
    vp->follow_dist = VIEW_RESET_24C;
    vp->bump_on = 0;
    vp->bump_dist = 0.0f;
    *(u32 *)((u8 *)vp + 0x21c) = 0;
}
