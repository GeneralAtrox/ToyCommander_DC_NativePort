#include "game.h"

/* Scales each part's envelope volumes by the part's volume. A part without the envelope flag has only points[0]. */
s32 SoundDef_ScaleVolumes(SoundDef *def)
{
    SoundPart *parts;
    s32 i;

    parts = (SoundPart *)def->parts;
    for (i = 0; i < def->count; i++) {
        SoundPart *part;
        SoundEnvPoint *points;
        f32 scale;
        s32 pointCount;
        s32 j;

        part = &parts[i];
        scale = (f32)SOUND_PART_VOLUME(part);
        pointCount = 1;
        if ((part->flags & SOUND_PART_ENVELOPE) != 0) {
            pointCount = SOUND_PART_POINT_COUNT(part);
        }

        points = SOUND_PART_POINTS(part);
        for (j = 0; j < pointCount; j++) {
            points[j].volume = points[j].volume * scale;
        }
    }
    return 1;
}
