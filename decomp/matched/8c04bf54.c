#include "tc_rt.h"

static void call_if_flag2(u32 rec)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    if (rd16(rec + 8) == 2) {
        args.r[0] = rec;
        (void)tc_call(0x8c04b17a, &args);
    }
}

void fn_8c04bf54(void)
{
    u32 rec = 0x8c0da3b4;
    s32 count = 128;

    do {
        call_if_flag2(rec);
        rec += 156;
        call_if_flag2(rec);
        rec += 156;
        call_if_flag2(rec);
        rec += 156;
        call_if_flag2(rec);
        rec += 156;
        count -= 4;
    } while (count > 0);
}
