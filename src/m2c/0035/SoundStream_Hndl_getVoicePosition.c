#include "common.h"

s32 Sg2ExSt_getPlayPosition();

/* Returns where the first voice stands in the sound buffer; 0 means that nothing is heard yet. */
s32 SoundStream_Hndl_getVoicePosition(s8 *arg0) {
    return Sg2ExSt_getPlayPosition(arg0 + 0x90, 0);
}
