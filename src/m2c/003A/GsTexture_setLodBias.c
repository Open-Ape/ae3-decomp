#include "common.h"



/* Sets the GS parameter K, the fixed part of the mipmap level, as fixed-point number of 12 bits. No caller in the game. */
void GsTexture_setLodBias(void *arg0, s64 arg1) {
    *(s64 *)((u8 *)arg0 + 0x18) = (*(s64 *)((u8 *)arg0 + 0x18) & ~(4095LL << 32)) | (arg1 << 32);
}
