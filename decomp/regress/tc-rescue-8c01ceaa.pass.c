#include "tc_rt.h"

/* Script-VM handler: fetch an operand type and an opcode (8c01be88), combine two operands (0xa7: 8c0268ca,
 * 0xa8: 8c0268a8) or convert one (0xaa: 8c0268ec), then add the next operand to the integer result slot (type 0xc4,
 * r10) or the float slot (r9). On any other opcode the original dereferences the caller's r9/r10 (never valid). */
u32 fn_8c01ceaa(u32 param_1)
{
    TcArgs args = {0};
    s32 type;
    s32 op;
    u32 a;
    u32 b;
    u32 r9 = 0;
    u32 r10 = 0;
    u32 res;
    f32 f;

    args.r[0] = param_1;
    type = (s16)tc_call(0x8c01be88u, &args);
    op = (s16)tc_call(0x8c01be88u, &args);
    if (op == 0xa7 || op == 0xa8) {
        a = tc_call(0x8c01ca2cu, &args);
        b = tc_call(0x8c01ca2cu, &args);
        args.r[0] = a;
        args.r[1] = b;
        res = tc_call(op == 0xa7 ? 0x8c0268cau : 0x8c0268a8u, &args);
        if (type == 0xc4) {
            r10 = res;
        } else {
            r9 = res;
        }
    } else if (op == 0xaa) {
        a = tc_call(0x8c01ca2cu, &args);
        args.r[0] = a;
        res = tc_call(0x8c0268ecu, &args);
        if (type == 0xc4) {
            r10 = res;
        } else {
            r9 = res;
        }
    }
    args.r[0] = param_1;
    args.r[1] = 0;
    if (type == 0xc4) {
        res = tc_call(0x8c01ca2cu, &args);
        wr32(r10, rd32(r10) + res);
    } else {
        f = tc_callf(0x8c01c0e8u, &args);
        wrf32(r9, rdf32(r9) + f);
    }
    return 0;
}
