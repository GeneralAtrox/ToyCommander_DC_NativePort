#include "tc_rt.h"

/* Calls a callee that takes its arguments in r4 and r5. */
static u32 call_r4_r5(u32 target, u32 a0, u32 a1)
{
    TcArgs args = {{0}, {0}};
    args.r[0] = a0;
    args.r[1] = a1;
    return tc_call(target, &args);
}

/* Calls a callee that takes its argument in r4 only. */
static u32 call_r4(u32 target, u32 a0)
{
    TcArgs args = {{0}, {0}};
    args.r[0] = a0;
    return tc_call(target, &args);
}

/* Stores r13 (or 0) at out_addr, then calls target(r13, *field_addr) if *field_addr != 0. */
static u32 slot_pair(u32 r13, u32 out_addr, u32 field_addr, u32 target)
{
    if (rd32(field_addr) == 0) {
        wr32(out_addr, 0);
        return r13;
    }
    wr32(out_addr, r13);
    return call_r4_r5(target, r13, rd32(field_addr));
}

/* Stores r13 (or 0) at out_addr, then calls target(r13) if (flags & mask) != 0. */
static u32 slot_flag(u32 r13, u32 out_addr, u32 flags, u32 mask, u32 target)
{
    if ((flags & mask) == 0) {
        wr32(out_addr, 0);
        return r13;
    }
    wr32(out_addr, r13);
    return call_r4(target, r13);
}

u32 fn_8c0399e0(s32 param_1, u32 param_2)
{
    u32 base = (u32)param_1;
    u32 count = rd32(base + 0x208);
    u32 r13 = param_2;
    u32 table;
    u32 entry;
    u32 r12;
    u32 flags;

    if (count == 0) {
        return r13;
    }

    table = rd32(rd32(0x8c0c78a0) + 0x184);
    entry = rd32(table + (count - 1) * 4);
    wr32(base + 0x20c, entry);
    wr32(base + 0x210, param_2);
    r12 = param_2;
    r13 = param_2 + 0x40;

    r13 = slot_pair(r13, r12 + 0x00, entry + 0x00, 0x8c0398be);
    r13 = slot_pair(r13, r12 + 0x04, entry + 0x08, 0x8c0398f0);
    r13 = slot_pair(r13, r12 + 0x08, entry + 0x10, 0x8c03992e);
    r13 = slot_pair(r13, r12 + 0x0c, entry + 0x18, 0x8c03992e);
    r13 = slot_pair(r13, r12 + 0x10, entry + 0x20, 0x8c03992e);
    r13 = slot_pair(r13, r12 + 0x14, entry + 0x40, 0x8c039960);
    wr32(r12 + 0x38, 0);
    wr32(r12 + 0x3c, 0);
    r13 = slot_pair(r13, r12 + 0x34, entry + 0x38, 0x8c0399aa);
    wr32(r12 + 0x1c, 0);
    wr32(r12 + 0x20, 0xffffffff);

    flags = rd32(entry + 0x48);
    if ((flags & 0x1) == 0) {
        wr32(r12 + 0x24, 0);
    } else {
        wr32(r12 + 0x24, r13);
        r13 = call_r4_r5(0x8c039990, r13, rd32(entry + 0x4c));
    }

    flags = rd32(entry + 0x48);
    if ((flags & 0x4) == 0) {
        wr32(r12 + 0x2c, 0);
    } else {
        wr32(r12 + 0x2c, r13);
        wr32(r13, 0);
        r13 = r13 + 4;
    }

    flags = rd32(entry + 0x48);
    r13 = slot_flag(r13, r12 + 0x28, flags, 0x10000, 0x8c039976);

    flags = rd32(entry + 0x48);
    r13 = slot_flag(r13, r12 + 0x18, flags, 0x40000, 0x8c039982);

    flags = rd32(entry + 0x48);
    if ((flags & 0x10) == 0) {
        wr32(r12 + 0x30, 0);
    } else {
        wr32(r12 + 0x30, r13);
        wr32(r13, 0);
        r13 = r13 + 4;
    }

    return r13;
}
