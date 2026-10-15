#include "tc_rt.h"

void fn_8c037936(s32 param_2, u32 param_3)
{
    /* r15 after the prologue: 0x8cffe000 - 0x10 (saved regs) - 0x34 (locals).
       The saved r11-r13/PR slots are not written here: their entry values are not reachable from C. */
    u32 r12 = (u32)param_2;
    u32 r11 = param_3;
    u32 r15 = 0x8cffdfbcu;
    u32 pc = rd32(r12 + 0x3cu);
    u8 b = rd8(pc);
    u32 r13 = pc + 4u;

    if (b == 0) {
        f32 fr8 = rdf32(r12 + 0x24u);
        f32 fr6 = rdf32(pc + 0x14u);
        f32 fr9 = rdf32(r12 + 0x28u);
        f32 fr7 = rdf32(pc + 0x18u);
        f32 fr5 = rdf32(r12 + 0x2cu);
        f32 fr4 = rdf32(pc + 0x1cu);
        fr9 = fr9 + fr7;
        fr8 = fr8 + fr6;
        fr5 = fr5 + fr4;
        wrf32(r15 + 0x30u, fr5);
        wrf32(r15 + 0x2cu, fr9);
        wrf32(r15 + 0x28u, fr8);
        {
            TcArgs a = { { r15 + 4u, r13 + 0x1cu, r13 + 0x40u, r15 + 0x28u }, { 0.0f }, { 0u } };
            tc_call(0x8c062696u, &a);
        }
        {
            TcArgs a = { { r12, r15 + 4u, 0u, 0u }, { 0.0f }, { 0u } };
            tc_call(0x8c0377b8u, &a);
        }
        fr9 = rdf32(r12 + 0x24u);
        fr7 = rdf32(pc + 0x14u);
        fr8 = rdf32(r12 + 0x28u);
        fr6 = rdf32(pc + 0x18u);
        fr5 = rdf32(r12 + 0x2cu);
        fr4 = rdf32(pc + 0x1cu);
        fr9 = fr9 + fr7;
        fr8 = fr8 + fr6;
        fr5 = fr5 + fr4;
        wrf32(r11 + 8u, fr5);
        wrf32(r11 + 4u, fr8);
        wrf32(r11, fr9);
        fr4 = rdf32(0x8c037abcu);
        {
            TcArgs a = { { r15 + 0x10u, r15 + 0x10u, 0u, r11 }, { fr4 }, { 0u } };
            tc_call(0x8c035566u, &a);
        }
        {
            TcArgs a = { { r11, r15 + 0x10u, 0u, 0u }, { 0.0f }, { 0u } };
            tc_call(0x8c0355deu, &a);
        }
        fr4 = rdf32(0x8c037ac8u);
        {
            TcArgs a = { { r15 + 0x1cu, r15 + 0x1cu, 0u, 0u }, { fr4 }, { 0u } };
            tc_call(0x8c035566u, &a);
        }
        {
            TcArgs a = { { r11, r15 + 0x1cu, 0u, 0u }, { 0.0f }, { 0u } };
            tc_call(0x8c0355deu, &a);
        }
    } else if (b == 1) {
        f32 fr3 = rdf32(r13 + 0x0cu);
        f32 fr2 = rdf32(0x8c037ac8u);
        wrf32(r15, fr3);
        f32 fr1 = rdf32(r15);
        fr3 = fr3 * fr2;
        f32 fr6 = fr3;
        fr3 = rdf32(0x8c037abcu);
        fr6 = -fr6;
        fr1 = fr1 * fr3;
        f32 fr5 = -fr1;
        {
            TcArgs a = { { r15 + 0x28u, r11, 0u, 0u }, { 0.0f, fr5, fr6 }, { 0u } };
            tc_call(0x8c035558u, &a);
        }
        {
            TcArgs a = { { r11, r12, r15 + 0x28u, 0u }, { 0.0f }, { 0u } };
            tc_call(0x8c062d38u, &a);
        }
        {
            TcArgs a = { { r11, r13, 0u, 0u }, { 0.0f }, { 0u } };
            tc_call(0x8c0355a0u, &a);
        }
        {
            TcArgs a = { { r11, r12 + 0x24u, 0u, 0u }, { 0.0f }, { 0u } };
            tc_call(0x8c0355a0u, &a);
        }
    }
}
