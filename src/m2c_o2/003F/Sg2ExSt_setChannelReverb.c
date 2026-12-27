#include "common.h"

typedef struct {
    s32 handle;
    u8 pad4[0x7C];
    s32 mode[8];
    s64 voices;
} Sound;

void Sg2Slot_enableReverb(u32 core, s32 bits);
void Sg2Slot_disableReverb(u32 core, s32 bits);

/* Finds the voice with the given index in the voice mask of the sound and clears (mode 0) or sets (mode 1) its
 * core bit. Mode -1 uses the stored mode. Each of the two cores has 24 voices. */
s32 Sg2ExSt_setChannelReverb(Sound *sound, s32 index, s32 mode)
{
    s64 voices;
    u64 i;
    s32 n = index;

    if (sound->handle < 0x10)
        return -1;
    if (mode == -1)
        mode = sound->mode[index];
    voices = sound->voices;
    for (i = 0; i < 48; i++) {
        /* matching device: a separate mask variable keeps the test as a shifted mask. */
        s64 bit = 1L << (s32)i;
        if (voices & bit) {
            if (--n < 0) {
                switch (mode) {
                case 0:
                    Sg2Slot_disableReverb(i >= 24, i < 24 ? 1 << (s32)i : 1 << (s32)(i - 24));
                    break;
                case 1:
                    Sg2Slot_enableReverb(i >= 24, i < 24 ? 1 << (s32)i : 1 << (s32)(i - 24));
                    break;
                }
                return 0;
            }
        }
    }
    return -1;
}
