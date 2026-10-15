#include "tc_rt.h"

void fn_8c043cb4(s32 param_1)
{
    TcArgs args;
    u32 pa;
    u32 g;
    u32 q;
    u32 slot10;
    u32 slot14;
    u32 slot1c;
    u32 slot20;
    u32 slot08;
    u32 slot04;
    u32 slot0c;
    f32 slot18;
    f32 slot24;
    f32 slot28;
    f32 slot2c;
    f32 slot30;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    u32 k;
    u32 m;
    u32 c;
    u32 b;
    u32 e;
    u32 d;
    u32 z;
    u32 ii;
    u32 jj;
    u32 idx;
    u32 bucket;
    u32 head;
    u32 node;
    u32 prev;
    u32 rv;

    pa = (u32)param_1;
    g = rd32(0x8c0c78a0u);
    q = rd32(g + 0xccu);
    slot10 = rd32(rd32(pa + 4u) + 0x108u);
    slot14 = q + 0xacu;

    fr2 = rdf32(q + 0xcu);
    fr0 = rdf32(q + 0x24u);
    fr3 = (f32)(s32)rd32(pa + 8u);
    fr2 = fr2 + fr0 * fr3;
    slot18 = fr2;

    fr2 = rdf32(q + 0x10u);
    fr0 = rdf32(q + 0x28u);
    fr3 = (f32)(s32)rd32(pa + 12u);
    fr2 = fr2 + fr0 * fr3;
    slot24 = fr2;

    fr2 = rdf32(q + 0x14u);
    fr0 = rdf32(q + 0x2cu);
    fr3 = (f32)(s32)rd32(pa + 16u);
    fr2 = fr2 + fr0 * fr3;
    slot30 = fr2;

    k = rd32(q + 0x40u);
    m = rd32(q + 0x3cu);
    slot1c = k * m;
    c = rd32(pa + 16u);
    slot08 = c * slot1c;
    b = rd32(pa + 12u);
    slot20 = b * m;
    slot0c = c;

    e = rd32(pa + 0x1cu);
    if ((s32)c >= (s32)e) {
        return;
    }

    do {
        slot2c = slot24;
        slot04 = slot20;
        jj = rd32(pa + 12u);
        d = rd32(pa + 0x18u);
        if ((s32)jj < (s32)d) {
            do {
                slot28 = slot18;
                ii = rd32(pa + 8u);
                z = rd32(pa + 0x14u);
                if ((s32)ii < (s32)z) {
                    do {
                        idx = slot08 + ii + slot04;
                        bucket = slot14 + idx * 12u;
                        head = rd32(bucket);
                        prev = bucket;
                        if (head != 0u) {
                            node = head;
                            for (;;) {
                                if (rd32(node + 4u) == rd32(pa + 4u)) {
                                    args.r[0] = q + 0x5cu;
                                    args.r[1] = 0u;
                                    args.r[2] = slot10;
                                    rv = tc_call(0x8c05fc28u, &args);
                                    if (rv == 0u) {
                                        wr32(node + 8u, 0u);
                                        wr32(prev, rd32(node));
                                        wr32(q + 0x58u, rd32(q + 0x58u) - 1u);
                                    }
                                    break;
                                }
                                prev = node;
                                node = rd32(node);
                                if (node == 0u) {
                                    break;
                                }
                            }
                        }
                        fr3 = rdf32(q + 0x24u);
                        fr2 = slot28;
                        ii = ii + 1u;
                        fr2 = fr2 + fr3;
                        slot28 = fr2;
                    } while ((s32)ii < (s32)rd32(pa + 0x14u));
                }

                fr3 = rdf32(q + 0x28u);
                fr2 = slot2c;
                jj = jj + 1u;
                fr2 = fr2 + fr3;
                slot2c = fr2;
                slot04 = slot04 + rd32(q + 0x3cu);
            } while ((s32)jj < (s32)rd32(pa + 0x18u));
        }

        slot0c = slot0c + 1u;
        fr3 = rdf32(q + 0x2cu);
        fr2 = slot30;
        fr2 = fr2 + fr3;
        slot30 = fr2;
        slot08 = slot08 + slot1c;
    } while ((s32)slot0c < (s32)rd32(pa + 0x1cu));
}
