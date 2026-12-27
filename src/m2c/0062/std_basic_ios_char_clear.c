#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_throw_ios_failure();
extern M2C_UNK D_00728FD8;

/* Sets the stream state, adding badbit if there is no buffer and throwing a stream failure if the exception mask
 * requires it. */
void std_basic_ios_char_clear(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, s32 *, 0xC0) != 0) {
        M2C_FIELD(arg0, s32 *, 0xC4) = arg1;
    } else {
        M2C_FIELD(arg0, s32 *, 0xC4) = (s32) (arg1 | 1);
    }
    if (M2C_FIELD(arg0, s32 *, 0xC4) & M2C_FIELD(arg0, s32 *, 0xBC)) {
        std_throw_ios_failure(&D_00728FD8);
    }
}
