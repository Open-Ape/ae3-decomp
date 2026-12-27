#include "common.h"
#include "m2c_macros.h"

M2C_UNK IpicStream_takeBlock();
M2C_UNK IpicStream_readNext();
s32 IpicStream_isReading();
void *Sg2ExSt_getUserData();

/* Called by the sound library, which sets the pace: orders the next block, tells whether a read still runs, or notes
 * that the stream is ready. */
s32 IpicStream_onAudioRequest(s32 arg0, u32 arg1, s32 arg2) {
    register s32 result __asm__("t7");
    void *p;
    p = Sg2ExSt_getUserData(arg0);
    switch (arg1) {
    case 1:
        if (IpicStream_isReading(p) != 0) { result = -1; break; }
        if (M2C_FIELD(p, s32 *, 8) == 2) IpicStream_readNext(p, arg2);
        else IpicStream_takeBlock(p, arg2);
        goto zero;
    case 8:
        result = IpicStream_isReading(p) == 0 ? 0 : -2;
        break;
    case 16:
        M2C_FIELD(p, s32 *, 8) = 3;
        goto zero;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    default:
zero:
        result = 0;
        break;
    }
    return result;
}
