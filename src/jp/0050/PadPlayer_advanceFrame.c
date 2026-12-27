/* Steps to the next pad record of a recording and reads 64 records (6 bytes each) at a time; `last` marks the last block. */
#ifdef VERSION_SCPS_15096
#include "common.h"

typedef struct {
    u8 record[64][6]; /* 0x000 */
    u8 last;          /* 0x180 */
    s32 count;        /* 0x184 */
    s32 index;        /* 0x188 */
    s32 file;         /* 0x18C */
} PadPlayback;

s32 sceRead(s32 file, void *data, s32 size);

static inline u8 atEnd(PadPlayback *play) {
    return play->last && play->index == play->count;
}

void PadPlayer_advanceFrame(PadPlayback *play) {
    if (atEnd(play))
        return;
    if (play->index < 0 || play->index == 62) {
        play->count = sceRead(play->file, play, sizeof(play->record)) / sizeof(play->record[0]);
        play->index = 0;
        play->last = play->count < 64;
    } else {
        play->index += 2;
    }
}
#endif
