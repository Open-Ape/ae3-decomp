#include "common.h"

#ifdef VERSION_SCPS_15096
typedef struct { u8 pad[0x24]; void *f64[2]; } G;
#else
typedef struct { u8 pad[0x64]; void *f64[2]; } G;
#endif
extern G D_00742C48;
void SoundStream_Hndl_update(void *);

/* Moves both streams on by one frame. */
void SoundStream_updateHandles(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (D_00742C48.f64[i] != NULL) {
            SoundStream_Hndl_update(D_00742C48.f64[i]);
        }
    }
}
