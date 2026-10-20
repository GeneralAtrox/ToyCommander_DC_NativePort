#include "tc_rt.h"

void fn_8c09af40(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6)
{
    u32 tbl = 0x8c0b0240u;
    u32 src = param_2;
    u32 outL = param_3;
    u32 outR = param_4;
    u32 count = (u32)param_1;
    s32 predL;
    s32 predR;
    s32 idxL;
    s32 idxR;
    u32 b;
    u32 loOff;
    u32 hiOff;
    s32 a;
    s32 d;
    s32 c;
    s32 w;
    s32 sum;
    s32 delta;
    u32 t;
    u32 hw;
    s32 h;

    predL = (s32)(s16)rd16(param_5);
    predR = (s32)(s16)rd16(param_5 + 2u);
    idxL = (s32)(s16)rd16(param_6);
    idxR = (s32)(s16)rd16(param_6 + 2u);

    do {
        b = rd8(src);
        src = src + 1u;
        loOff = (b & 0x0fu) * 4u;
        hiOff = ((b >> 4) & 0x0fu) * 4u;

        /* left channel, high nibble */
        a = (s32)(s8)rd8(tbl + hiOff);
        w = (s32)(s16)rd16(tbl + (u32)idxL * 2u + 0x40u);
        d = (s32)(s8)rd8(tbl + hiOff + 1u);
        sum = a * w + d;
        delta = sum >> 3;
        predL = (s32)((u32)predL + (u32)delta);
        t = (u32)predL + 0x8000u;
        hw = t >> 16;
        if (hw != 0u) {
            h = (s32)(s16)(u16)hw;
            if (h < 0) {
                predL = -32768;
            } else {
                predL = 32767;
            }
        }
        c = (s32)(s8)rd8(tbl + hiOff + 2u);
        wr16(outL, (u16)predL);
        outL = outL + 2u;
        idxL = (s32)((u32)idxL + (u32)c);
        if (idxL < 0) {
            idxL = 0;
        } else if (idxL > 88) {
            idxL = 88;
        }

        /* right channel, low nibble */
        a = (s32)(s8)rd8(tbl + loOff);
        w = (s32)(s16)rd16(tbl + (u32)idxR * 2u + 0x40u);
        d = (s32)(s8)rd8(tbl + loOff + 1u);
        sum = a * w + d;
        delta = sum >> 3;
        predR = (s32)((u32)predR + (u32)delta);
        t = (u32)predR + 0x8000u;
        hw = t >> 16;
        if (hw != 0u) {
            h = (s32)(s16)(u16)hw;
            if (h < 0) {
                predR = -32768;
            } else {
                predR = 32767;
            }
        }
        c = (s32)(s8)rd8(tbl + loOff + 2u);
        wr16(outR, (u16)predR);
        outR = outR + 2u;
        idxR = (s32)((u32)idxR + (u32)c);
        if (idxR < 0) {
            idxR = 0;
        } else if (idxR > 88) {
            idxR = 88;
        }
    } while (--count != 0u);

    wr16(param_5 + 2u, (u16)predR);
    wr16(param_5, (u16)predL);
    wr16(param_6 + 2u, (u16)idxR);
    wr16(param_6, (u16)idxL);
}
