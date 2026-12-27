#include "common.h"
#include "m2c_macros.h"

s32 getTexDb();
s32 TexDb_add();
M2C_UNK TexDb_uploadInStrips();
M2C_UNK MovieSystem_openIpuQueue();
s32 tim2_getSize();
void tim2_writeHeader(s32, s32, s32);
s32 MemoryManager_allocate();
M2C_UNK snprintf();
extern M2C_UNK D_00709068;
extern M2C_UNK D_00709090;
extern M2C_UNK D_007090A8;

/* Allocates a picture of the given width and height, registers it as a texture ipic_... and opens the queue of the
 * picture decoder; returns 0 if already done. */
s32 Ipicture_initialize(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x20];
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 0) == 0) {
        MovieSystem_openIpuQueue();
        temp_v0 = tim2_getSize(arg1, arg2);
        M2C_FIELD(arg0, s8 *, 0x14) = 0;
        M2C_FIELD(arg0, s32 *, 8) = -1;
        M2C_FIELD(arg0, s8 *, 0x15) = 0;
        temp_v0_2 = MemoryManager_allocate(temp_v0, &D_00709090, &D_00709068);
        M2C_FIELD(arg0, s32 *, 0) = temp_v0_2;
        tim2_writeHeader(temp_v0_2, arg1, arg2);
        M2C_FIELD(arg0, s32 *, 0xC) = arg1;
        M2C_FIELD(arg0, s32 *, 0x10) = arg2;
        snprintf(sp, 0x20, &D_007090A8, M2C_FIELD(arg0, s32 *, 0));
        temp_v0_3 = getTexDb();
        temp_v0_4 = TexDb_add(temp_v0_3, sp, M2C_FIELD(arg0, s32 *, 0), 0);
        M2C_FIELD(arg0, s32 *, 4) = temp_v0_4;
        TexDb_uploadInStrips(temp_v0_3, temp_v0_4);
        var_v0 = 1;
    }
    return var_v0;
}
