#include "common.h"
#include "m2c_macros.h"

M2C_UNK PathSequencePlayer_start();
s32 PathSequencePlayer_update();

s32 monkey_SequenceProcess_update(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x34) == 0) {
        s32 t = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x14);
        M2C_FIELD(arg0, u8 *, 0x34) = 1;
        PathSequencePlayer_start((u8 *)arg0 + 0x30, t, (u8 *)arg0 + 0x10);
    }
    return (PathSequencePlayer_update((u8 *)arg0 + 0x30) != 0) ? 0 : 2;
}
