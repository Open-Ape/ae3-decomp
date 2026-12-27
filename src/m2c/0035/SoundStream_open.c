#include "common.h"

typedef struct Slot {
    s32 busy;
} Slot;

typedef struct Mgr {
#ifdef VERSION_SCPS_15096
    u8 pad[0x24];
#else
    u8 pad[0x64];
#endif
    Slot *slots[2];
} Mgr;

extern Mgr D_00742C48;
extern s32 SoundStream_Hndl_open(Slot *, const char *);

/* Prepares a file of music or speech for playing and returns the number of its stream, or -1 if both are in use. */
s32 SoundStream_open(const char *arg)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_00742C48.slots[i]->busy == 0) {
            /* matching device: reload the selected slot for the call */
            __asm__("" : : : "memory");
            if (SoundStream_Hndl_open(D_00742C48.slots[i], arg))
                return i;
            break;
        }
    }
    return -1;
}
