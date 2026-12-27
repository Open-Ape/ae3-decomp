#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

/* Appends the tag that ends a packet chain; the renderer closes each frame with it unless another function was set. */
u64 *dmaPacket_addEnd(u64 *arg0) {
    arg0[1] = 0;
    arg0[0] = 0x70000000;
    arg0 += 2;
    return arg0;
}
