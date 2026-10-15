#include "game.h"

/* Sets a record's name to "..." (default name, NUL terminated). */
static void Record_SetDefaultName(char *name)
{
    name[0] = '.';
    name[1] = '.';
    name[2] = '.';
    name[3] = '\0';
}

/* Fills the level record of a group and index with its values, times and name, and sets its icon. Group 9 is
 * stored as group 8, index 2. */
void Record_Setup(s32 group, s32 index, s32 value_00, s32 value_04, s32 icon_id, s32 par_time)
{
    s32 slot_group = group;
    s32 slot_index = index;
    s32 record_index;
    s32 i;
    LevelRecord *record;

    if (group == 9) {
        slot_group = 8;
        slot_index = 2;
    }
    record_index = (s32)((u32)slot_group * 8u + (u32)slot_index - 1u);
    if (record_index >= RECORD_COUNT) {
        return;
    }

    g_currentRecord = record_index;
    record = &g_levelRecords[record_index];
    record->value_00 = value_00;
    record->value_04 = value_04;

    if (slot_index < 7 && slot_group < 8) {
        record->par_time = par_time;
        record->times[0] = par_time;
        strncpy(record->names[0], g_textStrings[RECORD_TEXT_LEVEL_NAME + slot_group], RECORD_NAME_LEN - 1);
    } else {
        record->par_time = par_time;
        record->times[0] = RECORD_TIME_DEFAULT;
        Record_SetDefaultName(record->names[0]);
    }
    record->names[0][RECORD_NAME_LEN - 1] = '\0';

    for (i = 1; i < RECORD_SCORE_COUNT; i++) {
        record->times[i] = RECORD_TIME_DEFAULT;
        Record_SetDefaultName(record->names[i]);
    }

    if (icon_id > 0) {
        record->icon = Texture_Get((u32)icon_id);
    }
}
