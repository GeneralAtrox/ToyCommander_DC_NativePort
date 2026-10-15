#include "game.h"

/* One step of movie playback: picks the frame to start from, feeds the decoder up to the target frame, then
 * runs the player's finish hook. Returns 0 or a negative error code. */
s32 fn_8c097534(u32 param_1)
{
    u8 *player = (u8 *)(uintptr_t)param_1;
    s32 frame;
    u8 *frame_table;
    u32 frame_flags;
    u32 chunk_bytes;
    u32 span;
    u32 state;
    u32 refresh;
    u32 handle;
    s32 slot;
    s32 decode_result;
    u32 status;
    s32 rect_x;   /* Lib_VideoGetRect writes x and y here (both get the same slot) */
    LibVideo *video;
    u32 finish;

    frame = *(s32 *)(player + 444);
    *(s32 *)(player + 436) = frame;
    if (frame < 0) {
        *(s32 *)(player + 436) = 0;
    }

    frame_table = (u8 *)(uintptr_t)fn_8c099302((s32)*(u32 *)(player + 8));
    if (*(s32 *)(player + 436) >= (s32)(*(u32 *)(frame_table + 16) - 1u)) {
        return -1994;
    }

    frame_flags = fn_8c098c40((s32)*(u32 *)(player + 8), 0, frame);
    while ((frame_flags & 8u) == 0u) {
        frame = frame - 1;
        if (frame < 0) {
            return -1994;
        }
        frame_flags = fn_8c098c40((s32)*(u32 *)(player + 8), 0, frame);
    }

    chunk_bytes = *(u32 *)(player + 480);
    if ((s32)chunk_bytes < 0) {
        span = 3u * MOVIE_PLAYER_BUFFER_BYTES(player);
        chunk_bytes = (u32)((s32)span / 4);
    }
    fn_8c097dee(*(u32 *)(player + 0), *(u32 *)(player + 4), (u32)frame, chunk_bytes);

    video = (LibVideo *)(uintptr_t)*(u32 *)(player + 16);
    if (*(u32 *)(player + 16) == 0u) {
        state = fn_8c09932a((s32)*(u32 *)(player + 0));
        refresh = 1u;
        if (state != 6u) {
            state = fn_8c09932a((s32)*(u32 *)(player + 0));
            refresh = (state == 7u) ? 1u : 0u;
        }
        if (refresh != 0u) {
            handle = fn_8c099316((s32)*(u32 *)(player + 8));
            fn_8c097114(handle, 1);
        }

        slot = fn_8c08edbc((s32)*(u32 *)(player + 8), (u32)(uintptr_t)(player + 132),
                           (u32)(uintptr_t)(player + 124), 1, 1);
        *(s32 *)(player + 116) = slot;

        video = (LibVideo *)(uintptr_t)(u32)fn_8c06de7c(*(u32 *)(player + 132));
        *(u32 *)(player + 16) = (u32)(uintptr_t)video;

        fn_8c08edbc((s32)*(u32 *)(player + 8), 0u, 0u, 2, 0);

        Lib_VideoGetRect(video, &rect_x, &rect_x, (s32 *)(player + 164), (s32 *)(player + 168));
    }

    if (frame < (s32)*(u32 *)(player + 436)) {
        do {
            slot = fn_8c08edbc((s32)*(u32 *)(player + 8), (u32)(uintptr_t)(player + 132),
                               (u32)(uintptr_t)(player + 124), 1, 1);
            *(s32 *)(player + 116) = slot;

            if (slot < 0) {
                if (slot == -1) {
                    return -1994;
                }
                status = fn_8c098a14((s32)*(u32 *)(player + 0), (s32)*(u32 *)(player + 472), -2);
                if ((s32)status < 0) {
                    return -1985;
                }
            } else {
                frame = frame + 1;
                decode_result = fn_8c06ddc0((s32)(uintptr_t)video, (s32)*(u32 *)(player + 132));
                if (decode_result >= 0) {
                    status = fn_8c06e032((s32)(uintptr_t)video, 0);
                } else {
                    status = 0u;
                }
                fn_8c08ef34((s32)*(u32 *)(player + 0), slot);
                *(s32 *)(player + 116) = -1;
                if ((s32)status < 0) {
                    if ((s32)status == -6) {
                        return -1991;
                    }
                    return -1986;
                }
            }
        } while (frame < (s32)*(u32 *)(player + 436));
    }

    finish = *(u32 *)(player + 60);
    status = ((u32 (*)(u32, u32, u32, u32))(uintptr_t)finish)(param_1, 0u, 0u, 0u);
    if ((s32)status >= 0) {
        *(s32 *)(player + 116) = -1;
        return 0;
    }
    return (s32)status;
}
