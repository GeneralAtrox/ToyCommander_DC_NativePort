#include "tc_rt.h"

void fn_8c049884(void)
{
    f32 scale;
    f32 t;
    u32 base;
    u32 node;
    u32 kind;
    u32 next;
    s32 count;

    scale = rdf32(0x8c049998);
    base = rd32(0x8c0c78a0);
    node = rd32(base + 348);
    count = (s32)rd32(base + 340);
    if (count <= 0) {
        return;
    }
    do {
        kind = rd32(node + 4);
        if (kind == 4 || kind == 5) {
            t = rdf32(node + 36);
            t = t * scale;
            wrf32(node + 36, t);
        }
        count = count - 1;
        next = rd32(node + 8);
        node = node + next;
    } while (count > 0);
}
