#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2StreamVoice_exit();
s32 Sg2ExSt_unreserveVoices();

/* Ends the playing of sound streams and gives their voices back; nothing in the game calls it. */
void Sg2ExSt_exit(void) {
    Sg2ExSt_unreserveVoices();
    Sg2StreamVoice_exit();
}
