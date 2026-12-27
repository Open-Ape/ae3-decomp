#include "common.h"
#include "m2c_macros.h"

/* Sets the volume of the stream, 0 to 100; it takes effect in the next update. */
s32 SoundStream_Hndl_setVolume(s32 *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x374) = arg1;
    return 1;
}
