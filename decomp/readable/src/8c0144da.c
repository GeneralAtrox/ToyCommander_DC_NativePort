#include "game.h"

/* Cheat codes: while the trigger is held, the buttons pressed each frame are shifted into g_cheatInput and
 * matched against g_cheatCodes. A partial match keeps the input alive until g_cheatDeadline; a full match
 * gives the code's reward and plays the cheat sound. */

static void Cheat_Reset(void)
{
    g_cheatDeadline = 0;
    Cheat_ClearInput();
}

static void Cheat_RefillAmmo(Entity *unit)
{
    Unit_AddAmmo1(unit, WEAPON_AMMO_MAX);
    Unit_AddAmmo2(unit, WEAPON_AMMO_MAX);
    Unit_AddAmmo3(unit, WEAPON_AMMO_MAX);
}

/* Sets the two bits of level 7 (LEVEL_BONUS_NUMBER) in a group's progress word. */
static void Cheat_MarkBonusPar(s32 group_index)
{
    g_progressFlags[group_index] = (u16)(g_progressFlags[group_index] | 0x3000u);
}

/* Gives the reward of a completed code. Returns 1 when the reward was given (the cheat sound plays then). */
static s32 Cheat_Reward(Player *player, s32 code)
{
    Entity *unit = player->followed;
    u32 needed = GAME_FLAG_CHEAT_08 | GAME_FLAG_CHEAT_10;
    s32 flags_set = (g_gameFlags & needed) == needed;

    switch (code) {
    case 0:
        if (!flags_set) {
            return 0;
        }
        Cheat_RefillAmmo(unit);
        return 1;
    case 1:
        if (!flags_set) {
            return 0;
        }
        Unit_RaiseMainWeaponLevel(unit);
        return 1;
    case 2:
        if (!flags_set) {
            return 0;
        }
        Unit_RaiseWeaponLevels(unit);
        return 1;
    case 3:
        if (!flags_set) {
            return 0;
        }
        Unit_RefillHealth(unit);
        return 1;
    case 4:
        if (!flags_set) {
            return 0;
        }
        Unit_RefillFuel(unit);
        return 1;
    case 5:
        Progress_UnlockAll();
        return 1;
    case 6:
        if (g_cheatEntryEnabled == 0) {
            return 0;
        }
        g_cheatCode6Hit = 1;
        return 1;
    case 7:
        g_bonusWeaponUnlocked = 1;
        return 1;
    case 8:
        if (g_cheatEntryEnabled == 0) {
            return 0;
        }
        g_cheatCode8Hit = 1;
        return 1;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        Cheat_MarkBonusPar(code - 9);
        return 1;
    case 16:
        Cheat_SetProgressBits();
        return 1;
    default:
        return 0;
    }
}

static void Cheat_PlaySound(void)
{
    const SoundDef *def = World_GetSoundDef(SOUND_CHEAT);

    Sound_Play(def, NULL, NULL, NULL, 0.0f, 1);
}

/* Returns 1 while a code is pending or was completed, 0 when the input was reset. */
s32 Cheat_Update(Player *player)
{
    PadState *pad = player->pad;
    u32 pressed = pad->pressed;
    s32 triggered = pad->trigger > CHEAT_TRIGGER_MIN;
    s32 count;
    u32 match_bytes;
    u32 *tail;
    s32 code;

    if (g_cheatDeadline != 0) {
        if (!triggered || g_gameTime > g_cheatDeadline) {
            Cheat_Reset();
            return 0;
        }
        if (pressed == 0) {
            return 1;
        }
    } else if (!triggered) {
        return 0;
    }

    memmove(g_cheatInput, &g_cheatInput[1], (u32)((CHEAT_CODE_LENGTH - 1) * sizeof(u32)));
    g_cheatInput[CHEAT_CODE_LENGTH - 1] = pressed;

    count = g_cheatInputCount;
    if (count < CHEAT_CODE_LENGTH) {
        count++;
        g_cheatInputCount = count;
        tail = &g_cheatInput[CHEAT_CODE_LENGTH - count];
    } else {
        tail = g_cheatInput;
    }
    match_bytes = (u32)(count * sizeof(u32));

    for (code = 0; code < CHEAT_CODE_COUNT; code++) {
        if (memcmp(tail, g_cheatCodes[code], match_bytes) != 0) {
            continue;
        }
        if (count != CHEAT_CODE_LENGTH) {
            g_cheatDeadline = g_gameTime + CHEAT_TIMEOUT;
            return 1;
        }
        Cheat_Reset();
        if (Cheat_Reward(player, code)) {
            Cheat_PlaySound();
        }
        return 1;
    }

    Cheat_Reset();
    return 0;
}
