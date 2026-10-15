#include "game.h"

/* Turns the current angle toward the target by the units the rate counter gives this step. The target is kept
 * one turn ahead or behind (0x10000) so that the 16-bit angle wraps the short way; reaching it stops the turn. */
u32 AimNode_Step(AimNode *node)
{
    s32 gained;
    s32 rate;
    u32 current;
    u32 target;
    int before;
    int arrived;

    gained = RateCounter_Take(AIM_NODE_RATE(node));
    current = (u32)node->current;
    if (gained == 0) {
        return current;
    }

    rate = node->rate.rate;
    target = node->target;
    if (rate > 0) {
        before = (s32)current > (s32)target;
        current = current + (u32)gained;
        if (before) {
            target = target + 0x10000u;
        }
        arrived = (s32)current >= (s32)target;
    } else {
        before = (s32)current >= (s32)target;
        current = current + (u32)gained;
        if (!before) {
            target = target - 0x10000u;
        }
        arrived = (s32)current <= (s32)target;
    }

    if (arrived) {
        node->rate.rate = 0;
        current = target;
    }

    current = current & 0xffffu;
    node->current = (s32)current;
    return current;
}
