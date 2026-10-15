#include "tc_rt.h"

/* jsr @r13 (0x8c040fae): r4 = param_1, r5 still holds param_2 at this point. */
static u32 call_8c040fae(s32 param_1, s32 param_2)
{
    TcArgs args = {{0}};
    args.r[0] = (u32)param_1;
    args.r[1] = (u32)param_2;
    return tc_call(0x8c040fae, &args);
}

/* jsr @r11 (0x8c0506fc): r4..r7 as the original sets them, fr5 not written by the original. */
static void call_8c0506fc(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = {{0}};
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    (void)tc_call(0x8c0506fc, &args);
}

void fn_8c023b0c(s32 param_1, s32 param_2)
{
    if (param_1 <= 0) {
        return;
    }
    switch (param_2) {
    case 6:
        wr32(0x8c0cc8fc, call_8c040fae(param_1, param_2));
        break;
    case 7:
        wr32(0x8c0cc900, call_8c040fae(param_1, param_2));
        break;
    case 0x2b: {
        u32 r = call_8c040fae(param_1, param_2);
        wr32(0x8c0cabc0 + 0x10, r);
        if (r != 0 && rd32(0x8c0cabc0 + 0x8) != 0) {
            call_8c0506fc(rd32(0x8c0cabc0 + 0x8), 0x8c0cabc0 + 0x18,
                          rd32(0x8c0cabc0 + 0x10), rd32(0x8c0a76c4));
        }
        break;
    }
    case 0x2c: {
        u32 r = call_8c040fae(param_1, param_2);
        wr32(0x8c0cabc0 + 0x14, r);
        if (r != 0 && rd32(0x8c0cabc0 + 0xc) != 0) {
            call_8c0506fc(rd32(0x8c0cabc0 + 0xc), 0x8c0cabc0 + 0x950,
                          rd32(0x8c0cabc0 + 0x14), rd32(0x8c0a76c4) + 0xfffffce0u);
        }
        break;
    }
    case 0x2e:
        wr32(0x8c0cdcbc, call_8c040fae(param_1, param_2));
        break;
    case 0x2f:
        wr32(0x8c0cdcc0, call_8c040fae(param_1, param_2));
        break;
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33: {
        u32 idx = (u32)(param_2 - 0x30) << 2;
        u32 r = call_8c040fae(param_1, param_2);
        wr32(0x8c0cdcc4 + idx, r);
        break;
    }
    case 0x34:
        wr32(0x8c0cdcb8, call_8c040fae(param_1, param_2));
        break;
    case 0x3e: {
        u32 r = call_8c040fae(param_1, param_2);
        wr32(0x8c0cf970, r);
        if (r != 0) {
            call_8c0506fc(0x8c0cf924, 0x8c0cf974, r, rd32(0x8c0a76c4));
        }
        break;
    }
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4a:
    case 0x4b:
    case 0x4c:
    case 0x4d:
    case 0x4e: {
        u32 addr = 0x8c0d02e0 + ((u32)(param_2 - 0x47) << 4);
        u32 r = call_8c040fae(param_1, param_2);
        wr32(addr, r);
        break;
    }
    case 0x4f:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56: {
        u32 addr = 0x8c0d02e0 + ((u32)(param_2 - 0x4f) << 4);
        u32 r = call_8c040fae(param_1, param_2);
        wr32(addr + 0x4, r);
        break;
    }
    case 0x57:
    case 0x58:
    case 0x59:
    case 0x5a:
    case 0x5b:
    case 0x5c:
    case 0x5d:
    case 0x5e: {
        u32 addr = 0x8c0d02e0 + ((u32)(param_2 - 0x57) << 4);
        u32 r = call_8c040fae(param_1, param_2);
        wr32(addr + 0x8, r);
        break;
    }
    case 0x5f:
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x66: {
        u32 addr = 0x8c0d02e0 + ((u32)(param_2 - 0x5f) << 4);
        u32 r = call_8c040fae(param_1, param_2);
        wr32(addr + 0xc, r);
        break;
    }
    case 0x68:
    case 0x69:
    case 0x6a:
    case 0x6b:
    case 0x6c:
    case 0x6d: {
        u32 addr = 0x8c0ce60c + ((u32)(param_2 - 0x68) << 2);
        u32 r = call_8c040fae(param_1, param_2);
        wr32(addr, r);
        break;
    }
    case 0x6e: {
        u32 r = call_8c040fae(param_1, param_2);
        wr32(0x8c0ce624, r);
        break;
    }
    case 0x6f: {
        u32 r = call_8c040fae(param_1, param_2);
        wr32(0x8c0ce628, r);
        break;
    }
    case 0x71: {
        u32 r = call_8c040fae(param_1, param_2);
        wr32(0x8c0ce630, r);
        break;
    }
    case 0x7e: {
        u32 r = call_8c040fae(param_1, param_2);
        wr32(0x8c0d0ddc, r);
        if (r != 0) {
            u32 base = 0x8c0d0cac;
            call_8c0506fc(base, 0x8c0d0de0, r, rd32(0x8c0a76c4));
            wr32(base + 0x84, 0x8c0d0de0);
            wr32(base + 0xd0, 0x8c0d0de0);
            wr32(base + 0x11c, 0x8c0d0de0);
        }
        break;
    }
    case 0x83: {
        u32 r = call_8c040fae(param_1, param_2);
        wr32(0x8c0d1764, r);
        break;
    }
    case 0x84: {
        u32 r = call_8c040fae(param_1, param_2);
        wr32(0x8c0d1768, r);
        break;
    }
    default:
        break;
    }
}
