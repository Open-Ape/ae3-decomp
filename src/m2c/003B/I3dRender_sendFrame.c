#include "common.h"
#include "m2c_macros.h"

s32 I3dRender_getChain();
s32 *sceDmaGetChan(M2C_UNK);
M2C_UNK sceDmaSync(s32 *, M2C_UNK, M2C_UNK);
M2C_UNK sceDmaSend(s32 *, s32);

/* Starts the drawing of the finished frame: sends its packet chain to the vector unit as soon as the channel is free. */
s32 I3dRender_sendFrame(char *arg0) {
    s32 *temp_v0;
    s32 temp_s1;

    temp_s1 = I3dRender_getChain(arg0);
    temp_v0 = sceDmaGetChan(1);
    *temp_v0 |= 0x40;
    sceDmaSync(temp_v0, 0, 0);
    if (temp_s1 != 0) {
        sceDmaSend(temp_v0, temp_s1);
    }
    return 0;
}
