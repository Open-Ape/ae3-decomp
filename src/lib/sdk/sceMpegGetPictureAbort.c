#include "common.h"
#include "m2c_macros.h"

void sceMpegGetPictureAbort(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x878) = 1;
}
