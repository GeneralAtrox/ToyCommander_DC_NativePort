#include "game.h"

/* Copies the caller's data into a sound RAM buffer of its size rounded up to 4 bytes. On success *data points
 * to the uploaded copy; on failure (or empty input) *size is set to 0. */
void SoundRam_Upload(void **data, u32 *size)
{
    void *buffer = (void *)0;
    u32 length;
    u32 roundedLength;

    length = *size;
    if (length != 0) {
        roundedLength = (length + 3u) & 0xfffffffcu;
        if (amHeapAlloc(&buffer, roundedLength, 4u, 2u, (SdkProc)0) != 0) {
            SoundRam_Write(buffer, *data, (s32)roundedLength);
            *data = buffer;
            return;
        }
    }
    *size = 0;
}
