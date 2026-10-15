#include "game.h"

/* Sets game value `index` to `value`. Values 0..3 are stored as they are. Index 4 is the HUD team: setting it
 * to a new team plays SOUND_VALUE_SET, unless the new value is 8. Indices 5..7 are stored. Indices 8..11 count
 * the value per player (g_playerTallies[index - 8].counts[value]). Indices 12..15 count the players of team
 * index - 12. Only values 0..3 are counted. */
void Game_SetValue(s32 value, u32 index)
{
    const SoundDef *sound;
    s32 team;
    s32 player;

    if (index >= GAME_VALUE_COUNT) {
        return;
    }
    if (index < 4u) {
        g_gameValues[index] = value;
        return;
    }
    if (index == GAME_VALUE_HUD_TEAM) {
        if (value != g_hudTeam && value != GAME_VALUE_TALLY_FIRST) {
            sound = World_GetSoundDef(SOUND_VALUE_SET);
            Sound_Play(sound, NULL, NULL, NULL, 0.0f, 1);
        }
        g_hudTeam = value;
        return;
    }
    if (index == 5u) {
        g_gameValue5 = value;
        return;
    }
    if (index == 6u) {
        g_gameValue6 = value;
        return;
    }
    if (index == 7u) {
        g_gameValue7 = value;
        return;
    }
    if (value < 0 || value >= 4) {
        return;
    }
    if (index < GAME_VALUE_TEAM_TALLY_FIRST) {
        g_playerTallies[index - GAME_VALUE_TALLY_FIRST].counts[value] += 1;
        return;
    }
    team = (s32)index - GAME_VALUE_TEAM_TALLY_FIRST;
    for (player = 0; player < PLAYER_COUNT; player++) {
        if (g_playerSetups[player].team == team) {
            g_playerTallies[player].team_count += 1;
        }
    }
}
