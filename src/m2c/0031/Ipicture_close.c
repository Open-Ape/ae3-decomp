#include "common.h"
#include "m2c_macros.h"

void ipuQueue_run();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *getTexDb(void);
void TexDb_removeAt(void *, s32, s32);
M2C_UNK MovieSystem_closeIpuQueue();
M2C_UNK MemoryManager_free();
void Ipicture_update();

/* Waits until a running decoding is over, then removes the texture of the picture and frees it. */
s32 Ipicture_close(void *arg0) {
    s32 var_v0;
    void *var_s0;

    var_v0 = 0;
    var_s0 = arg0;
    if (M2C_FIELD(arg0, s32 *, 0) == 0) {
        goto block_6;
    }
    if (M2C_FIELD(arg0, s32 *, 8) < 0) {
        goto block_5;
    }
    ipuQueue_run();
loop_3:
    if (M2C_FIELD(var_s0, s32 *, 8) < 0) {
        goto block_5;
    }
    Ipicture_update(var_s0);
    goto loop_3;
block_5:
    TexDb_removeAt(getTexDb(), M2C_FIELD(var_s0, s32 *, 4), 0);
    M2C_FIELD(var_s0, s32 *, 4) = -1;
    MemoryManager_free(M2C_FIELD(var_s0, s32 *, 0));
    M2C_FIELD(var_s0, s32 *, 0) = 0;
    MovieSystem_closeIpuQueue();
    var_v0 = 1;
block_6:
    return var_v0;
}
