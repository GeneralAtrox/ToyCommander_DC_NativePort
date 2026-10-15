#include "tc_rt.h"

/* Calls a per-node handler: r4 = node, r5 = param_1, fr8 = param_fr8. r14 is runtime state the callee reads. */
static void call_node_handler(u32 target, u32 node, u32 param_1, f32 param_fr8)
{
    TcArgs args = {0};

    args.r[0] = node;
    args.r[1] = param_1;
    args.fr[4] = param_fr8;
    sh4_set_r(14, sh4_r(14));
    (void)tc_call(target, &args);
}

void fn_8c036fc8(u32 param_1, f32 param_fr8)
{
    u32 g;
    u32 node;
    u32 v;

    /* mov.l r13,@-r15 ; mov.l r12,@-r15 (the sts.l PR,@-r15 slot is not modelled: PR is not accessible) */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, param_1);

    g = rd32(0x8c0c78a0u);
    if (rd32(g + 572u) != 0u) {
        node = rd32(g + 564u);
        while (node != 0u) {
            if ((rd32(node + 100u) & 2u) == 0u &&
                (rd32(rd32(node + 264u) + 276u) & 4u) == 0u) {
                v = rd32(rd32(node + 256u));
                if (v == 10u) {
                    call_node_handler(0x8c036a18u, node, param_1, param_fr8);
                } else if (v == 11u) {
                    call_node_handler(0x8c036b44u, node, param_1, param_fr8);
                } else if (v == 12u) {
                    call_node_handler(0x8c036cf0u, node, param_1, param_fr8);
                }
            }
            node = rd32(rd32(node + 268u) + 700u);
        }
    }
}
