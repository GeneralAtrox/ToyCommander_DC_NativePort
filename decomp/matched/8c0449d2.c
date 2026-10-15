#include "tc_rt.h"

void fn_8c0449d2(s32 param_1, s32 param_2, s32 param_3)
{
    u32 p;
    u32 x;
    u32 y;
    u32 z;
    u32 p2z;
    u32 p3;
    u32 idx;
    u32 slot;
    u32 node;
    u32 type;
    u32 obj;
    u32 fn;
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f } };

    /* Table lookup: x = *(*(0x8c0c78a0) + 0xcc). */
    p = rd32(0x8c0c78a0);
    x = rd32(p + 0xcc);
    y = rd32(x + 0x40);
    z = rd32(x + 0x3c);

    p2z = (u32)param_2 * z;
    p3 = (u32)param_3;
    idx = (u32)param_1 + p2z + p3 * y * z;
    slot = x + 0xac + idx * 12;

    node = rd32(slot);
    while (node != 0) {
        type = rd32(node + 8);
        if (type == 1 || type == 3) {
            obj = rd32(node + 4);
            if (rd32(obj + 0x6c) != rd32(x)) {
                wr32(obj + 0x6c, rd32(x));
                if (rd32(obj + 0x118) != 0 && (rd32(obj + 0x64) & 2) == 0) {
                    fn = rd32(obj + 0x118);
                    args.r[0] = obj;
                    args.r[1] = p2z;
                    args.r[2] = p3;
                    args.r[3] = z;
                    tc_call(fn, &args);
                }
            }
        } else if (type == 5) {
            obj = rd32(node + 4);
            if (rd32(obj + 0xf4) != rd32(x)) {
                wr32(obj + 0xf4, rd32(x));
                args.r[0] = obj;
                args.r[1] = p2z;
                args.r[2] = p3;
                args.r[3] = z;
                tc_call(0x8c017040, &args);
            }
        } else if (type == 6) {
            obj = rd32(node + 4);
            if (rd32(obj) != rd32(x)) {
                wr32(obj, rd32(x));
                args.r[0] = obj;
                args.r[1] = p2z;
                args.r[2] = p3;
                args.r[3] = z;
                tc_call(0x8c011260, &args);
            }
        }
        node = rd32(node);
    }
}
