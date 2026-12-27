#include "common.h"

typedef struct { u8 pad[0x20]; void *f20; } G;
extern G D_00742C48;
extern s32 D_00742C68;
void Sg2ExSt_setCallback(void *);
void SoundStream_ignoreStreamEvent(void);

/* Reserves the stream buffer by setting the function for its events; returns 0 if somebody else has it. */
s32 SoundStream_setCallback(void *cb) {
    if (cb == NULL) {
        D_00742C68 = 0;
        Sg2ExSt_setCallback(SoundStream_ignoreStreamEvent);
    } else {
        if (D_00742C48.f20 != NULL) {
            return 0;
        }
        D_00742C48.f20 = cb;
        Sg2ExSt_setCallback(cb);
    }
    return 1;
}
