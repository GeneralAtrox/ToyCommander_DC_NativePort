#include "tc_rt.h"

/* Stack words for a call made with r15 = sp: s[i] = @(4*i,r15). */
static TcArgs stack_args(u32 sp)
{
    TcArgs a;
    u32 i;

    for (i = 0; i < 4; i++) {
        a.r[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(sp + 4 * i);
    }
    return a;
}

void fn_8c030cf4(void)
{
    /* r15 in the body: entry 0x8cffe000 minus the 5 saved words and the 4-byte local.
       The saved r10-r13 and PR are not modelled: their values are not visible here. */
    const u32 sp = 0x8cffdfe8u;
    const u32 status = 0x8c0a5a6cu;
    TcArgs a;
    u32 flags;

    a = stack_args(sp);
    (void)tc_call(0x8c028726u, &a);
    if (rd32(0x8c0a5b30u) != 0) {
        return;
    }
    if (rd32(0x8c0a72e0u) != 0) {
        a = stack_args(sp);
        (void)tc_call(0x8c02f330u, &a);
    }
    if ((rd32(status) & 0x20000000u) != 0) {
        a = stack_args(0x8cffe000u);
        (void)tc_call(0x8c02da80u, &a);
        return;
    }
    if (rd32(0x8c0a5b28u) != 0) {
        a = stack_args(sp);
        (void)tc_call(0x8c03054cu, &a);
    }
    if (rd32(0x8c0a5b40u) != 0) {
        wrf32(sp, rdf32(0x8c0a5b38u));
        wr32(0x8c0a5b40u, 0);
        a = stack_args(sp);
        a.r[0] = 0x8c0a5b38u;
        (void)tc_call(0x8c0486e0u, &a);
        if (rdf32(sp) != rdf32(0x8c0a5b38u)) {
            wr32(0x8c0a5b44u, 1);
        }
    }
    if (rd32(0x8c0a5b48u) != 0) {
        a = stack_args(sp);
        a.r[0] = 0;
        (void)tc_call(0x8c02a810u, &a);
        wr32(0x8c0a5b48u, 0);
    } else if (rd32(0x8c0a5b4cu) != 0) {
        a = stack_args(sp);
        a.r[0] = 1;
        (void)tc_call(0x8c02a810u, &a);
        wr32(0x8c0a5b4cu, 0);
    }
    if (rd32(0x8c0a5b50u) != 0) {
        a = stack_args(sp);
        (void)tc_call(0x8c03039cu, &a);
    }
    flags = rd32(status);
    if ((flags & 0x00800000u) != 0) {
        wr32(status, rd32(status) & 0xff7fffffu);
        a = stack_args(0x8cffe000u);
        (void)tc_call(0x8c02bf80u, &a);
        return;
    }
    if ((flags & 0x02000000u) != 0) {
        wr32(status, rd32(status) & 0xfdffffffu);
        a = stack_args(sp);
        (void)tc_call(0x8c02c156u, &a);
    } else if ((flags & 0x04000000u) != 0) {
        wr32(status, rd32(status) & 0xfbffffffu);
        a = stack_args(sp);
        (void)tc_call(0x8c02c1b2u, &a);
    }
    if ((rd32(status) & 0x00100000u) == 0 || rd32(0x8c0a61b0u) == 0) {
        if ((rd32(status) & 0x00000001u) != 0) {
            wr32(status, rd32(status) & 0xfffffffeu);
            a = stack_args(sp);
            (void)tc_call(0x8c03064cu, &a);
        }
    }
    if ((rd32(status) & 0x00020000u) != 0) {
        a = stack_args(sp);
        (void)tc_call(0x8c02d97cu, &a);
    }
    if ((rd32(status) & 0x00100000u) == 0 && (rd32(status) & 0x08000000u) != 0) {
        wr32(status, rd32(status) & 0xf7ffffffu);
        a = stack_args(sp);
        a.r[0] = rd32(0x8c0a5af4u);
        a.r[1] = rd32(0x8c0a5af8u);
        (void)tc_call(0x8c02ed6cu, &a);
    } else {
        wr32(0x8c0a5afcu, 0);
    }

    flags = rd32(status);
    if ((flags & 0x00100000u) != 0) {
        wr32(status, rd32(status) & 0xffffffefu);
        a = stack_args(sp);
        (void)tc_call(0x8c02e5ccu, &a);
    } else if ((flags & 0x00000010u) != 0) {
        wr32(status, rd32(status) & 0xffffffefu);
        a = stack_args(sp);
        (void)tc_call(0x8c02a204u, &a);
    } else if ((flags & 0x00000040u) != 0) {
        wr32(status, rd32(status) & 0xffffffbfu);
        a = stack_args(sp);
        (void)tc_call(0x8c02a41au, &a);
    } else if ((flags & 0x00000080u) != 0) {
        wr32(status, rd32(status) & 0xffffff7fu);
        a = stack_args(sp);
        (void)tc_call(0x8c02b026u, &a);
    } else if ((flags & 0x00400000u) != 0) {
        wr32(status, rd32(status) & 0xffbfffffu);
        a = stack_args(sp);
        (void)tc_call(0x8c02c1e0u, &a);
    } else if ((flags & 0x00200000u) != 0) {
        wr32(status, rd32(status) & 0xffdfffffu);
        a = stack_args(sp);
        (void)tc_call(0x8c02bc74u, &a);
    } else if ((flags & 0x00000200u) != 0) {
        wr32(status, rd32(status) & 0xfffffdffu);
        a = stack_args(sp);
        (void)tc_call(0x8c02c8d2u, &a);
    } else if (rd32(0x8c0a5b74u) != 0) {
        wr32(0x8c0a5b74u, 0);
        a = stack_args(sp);
        (void)tc_call(0x8c02c864u, &a);
    } else if ((flags & 0x00000800u) != 0) {
        wr32(status, rd32(status) & 0xfffff7ffu);
        a = stack_args(sp);
        (void)tc_call(0x8c028114u, &a);
    } else if ((flags & 0x00001000u) != 0) {
        wr32(status, rd32(status) & 0xffffefffu);
        a = stack_args(sp);
        (void)tc_call(0x8c02c998u, &a);
    } else if ((flags & 0x00004000u) != 0) {
        wr32(status, rd32(status) & 0xffffbfffu);
        a = stack_args(sp);
        (void)tc_call(0x8c02cb48u, &a);
    } else if ((flags & 0x00008000u) != 0) {
        u32 v = rd32(0x8c0a6118u);

        if (rd32(0x8c0a6190u) != v) {
            wr32(0x8c0a6190u, v);
            wr32(0x8c0a5afcu, 0);
            wr32(0x8c0a5af4u, rd32(0x8c0a611cu + 8u * v) - 1u);
            wrf32(0x8c0a5b38u, 0.0f);
        }
        wr32(status, rd32(status) & 0xffff7fffu);
        a = stack_args(sp);
        (void)tc_call(0x8c02e0d6u, &a);
    } else if ((flags & 0x80000000u) != 0) {
        wr32(status, rd32(status) & 0x7fffffffu);
        a = stack_args(sp);
        (void)tc_call(0x8c02fad8u, &a);
    }

    if ((rd32(status) & 0x00040000u) != 0) {
        wr32(status, rd32(status) & 0xfffbffffu);
        a = stack_args(sp);
        (void)tc_call(0x8c02e340u, &a);
    }
    if ((rd32(status) & 0x00000020u) != 0) {
        a = stack_args(sp);
        a.r[0] = 1;
        a.fr[0] = 1.0f;
        (void)tc_call(0x8c02aa20u, &a);
    }
    if ((rd32(status) & 0x40000000u) != 0) {
        wr32(status, rd32(status) & 0xbfffffffu);
        a = stack_args(sp);
        (void)tc_call(0x8c02f874u, &a);
    } else if ((rd32(status) & 0x00000100u) != 0) {
        wr32(status, rd32(status) & 0xfffffeffu);
        a = stack_args(sp);
        (void)tc_call(0x8c02b238u, &a);
    } else if ((rd32(status) & 0x00010000u) != 0) {
        wr32(status, rd32(status) & 0xfffeffffu);
        a = stack_args(sp);
        (void)tc_call(0x8c02d368u, &a);
    }

    if (rd32(0x8c0a5ad8u) != 0) {
        a = stack_args(sp);
        (void)tc_call(0x8c030c88u, &a);
        wr32(0x8c0a5ad8u, 0);
    }
    wr32(0x8c0a5a88u, 0);
}
