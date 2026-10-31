#include "game.h"

/* Builds g_sysConfigFlags from the system configuration: sound mode, country, language and broadcast
 * standard. Each query that fails leaves its bits clear. T is left set to whether the broadcast standard
 * was recognised (the callers read it). */
void Sys_ReadConfig(void)
{
    s32 value;
    s32 result;

    g_sysConfigFlags = 0u;

    value = 0;
    result = Sy_CfgGetSoundMode(&value);
    if (result == 0 && value == 0) {
        g_sysConfigFlags |= 0x1u;
    }

    /* The country code is an ASCII digit. */
    result = Sy_CfgGetCountry(&value);
    if (result == 0) {
        switch (value) {
        case '0':
            g_sysConfigFlags |= 0x2u;
            break;
        case '1':
            g_sysConfigFlags |= 0x4u;
            break;
        case '2':
            g_sysConfigFlags |= 0x8u;
            break;
        default:
            break;
        }
    }

    result = Sy_CfgGetLanguage(&value);
    if (result == 0) {
        switch (value) {
        case SY_CFG_LANG_JAPANESE:
            g_sysConfigFlags |= 0x10u;
            break;
        case SY_CFG_LANG_ENGLISH:
            g_sysConfigFlags |= 0x20u;
            break;
        case SY_CFG_LANG_GERMAN:
            g_sysConfigFlags |= 0x40u;
            break;
        case SY_CFG_LANG_FRENCH:
            g_sysConfigFlags |= 0x80u;
            break;
        case SY_CFG_LANG_SPANISH:
            g_sysConfigFlags |= 0x100u;
            break;
        case SY_CFG_LANG_ITALIAN:
            g_sysConfigFlags |= 0x200u;
            break;
        default:
            break;
        }
    }

    /* A VGA cable has no broadcast setting to read. */
    if (syCblCheck() == SYE_CBL_VGA) {
        g_sysConfigFlags |= 0x00100000u;
        sh4_set_t(1);
        return;
    }

    result = Sy_CfgGetBroadcast(&value);
    if (result != 0) {
        sh4_set_t(0);
        return;
    }
    switch (value) {
    case '0':
        g_sysConfigFlags |= 0x00010000u;
        break;
    case '1':
        g_sysConfigFlags |= 0x00020000u;
        break;
    case '2':
        g_sysConfigFlags |= 0x00040000u;
        break;
    case '3':
        g_sysConfigFlags |= 0x00080000u;
        break;
    default:
        sh4_set_t(0);
        return;
    }
    sh4_set_t(1);
}
