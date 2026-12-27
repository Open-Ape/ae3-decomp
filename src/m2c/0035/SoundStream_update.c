#include "common.h"
#include "m2c_macros.h"

M2C_UNK SoundStream_testWithPad();
void SoundStream_updateHandles();
extern u8 D_00697D54;
extern s32 D_00697F54;
extern s32 D_00742C4C;

/* Moves the sound streams on by one frame; the first call also sets the address of their buffer in sound memory, which
 * is not known at the program start. */
void SoundStream_update(void) {
    if (D_00697D54 == 0) {
        D_00742C4C = D_00697F54;
        D_00697D54 = 1;
    }
    SoundStream_updateHandles();
    SoundStream_testWithPad();
}
