#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2ExSt_reserveVoices(M2C_UNK, s32);

/* Reserves a number of voices for streams on the first core of the sound chip. */
void Sg2ExSt_reserveCore0Voices(s32 arg0) {
    Sg2ExSt_reserveVoices(0, arg0);
}
