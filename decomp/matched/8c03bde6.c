#include "tc_rt.h"

/* *(base + off) += delta, as one mov.l load / add / mov.l store. */
static void add_word(u32 base, u32 off, u32 delta)
{
    wr32(base + off, rd32(base + off) + delta);
}

void fn_8c03bde6(void)
{
    u32 i = 1;
    u32 base;
    u32 v;
    u32 count;
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    for (;;) {
        base = rd32(0x8c0c78a0u);
        count = rd32(base + 0x180u);
        if ((s32)i > (s32)count) {
            break;
        }

        args.r[0] = rd32(base + 0x184u);
        args.r[1] = count;
        args.r[2] = i;
        v = tc_call(0x8c0398b0u, &args);

        add_word(v, 0x04u, v);
        add_word(v, 0x0cu, v);
        add_word(v, 0x50u, v);
        add_word(v, 0x14u, v);
        add_word(v, 0x1cu, v);
        add_word(v, 0x24u, v);
        add_word(v, 0x4cu, v);
        add_word(v, 0x2cu, v);
        add_word(v, 0x34u, v);
        add_word(v, 0x3cu, v);
        add_word(v, 0x60u, v);
        add_word(v, 0x7cu, v);
        add_word(v, 0x80u, v);
        add_word(v, 0x84u, v);
        add_word(v, 0x64u, v);
        add_word(v, 0x74u, v);
        add_word(v, 0x78u, v);
        add_word(v, 0x6cu, v);
        add_word(v, 0x70u, v);
        add_word(v, 0x54u, v);
        add_word(v, 0x58u, v);
        add_word(v, 0x5cu, v);
        add_word(v, 0x88u, v);
        add_word(v, 0x8cu, v);
        add_word(v, 0x90u, v);
        add_word(v, 0x44u, v);
        add_word(v, 0x94u, v);

        i = i + 1u;
    }
}
