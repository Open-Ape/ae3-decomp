#include "common.h"

/* Picture packet: an aligned header with one size per slice, then the slices, each padded to 64 bytes. */
struct Picture {
    u8 pad[0x18];
    u8 kind;
    u8 pad19[3];
    s32 count;
    u16 sizes[1];
};

extern "C" {
s32 *getTexDb(void);
s32 TexDb_getPixels(s32 *manager, s32 id);
void TexDb_getSize(s32 *manager, s32 id, s32 *width, s32 *height);
s32 ipuQueue_add(const void *data, s32 buffer, u16 length, u16 count, u8 format, u8 kind);
}

/* Queues one transfer per slice and returns the number of slices. */
extern "C" s32 ipicStream_queuePicture(Picture *picture, s32 *ids, u8 format, s32 *jobs, u8 separate) {
    s32 count = picture->count;
    s32 width, height;
    u8 *data = (u8 *)picture + ((count * sizeof(u16) + 0x20 + 63) / 64) * 64;
    s32 *manager = getTexDb();

    if (count == 1) separate = 0;
    s32 buffer = TexDb_getPixels(manager, ids[0]);
    s32 *widthOut = &width, *heightOut = &height;
    TexDb_getSize(manager, ids[0], widthOut, heightOut);
    if (count >= 2) width = 16;
    s32 size = width * height * 4;

    for (s32 i = 0; i < count; i++) {
        if (separate) buffer = TexDb_getPixels(manager, ids[i]);
        jobs[i] = ipuQueue_add(data, buffer, picture->sizes[i], size / 16, format, picture->kind);
        buffer += size;
        data += ((picture->sizes[i] * 16 + 63) >> 6) << 6;
    }
    return count;
}
