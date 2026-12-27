#include "common.h"

typedef struct { u8 pad[6]; s16 h6; s32 f8; } T;
typedef struct { u8 pad[0xC]; T *fC; u8 pad2[0x36C]; s32 f37C; } S;

/* Returns the time of the stream in seconds, worked out from the amount of data that was read. */
f32 SoundStream_Hndl_getTime(S *p) {
    T *t = p->fC;
    return (f32)(p->f37C / 16 * 28) / (f32)(t->f8 * t->h6);
}
