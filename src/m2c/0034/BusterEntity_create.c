#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
int player_getCharacter();
int player_getCostume();
M2C_UNK playerFile_make();
M2C_UNK BusterEntity_construct(s32, s32, void *, s128, s128, s32, f32, f32);
extern s32 D_00697C34;
extern M2C_UNK D_00712A68;
extern M2C_UNK D_00712A88;

/* Launches a net over the supplied distance or returns zero if another net is already active. */
s32 BusterEntity_create(void *arg0, s128 arg1, s128 arg2, s32 arg3, f32 fparg0, f32 fparg1) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 temp_s0;
    s32 temp_v0;
    s32 var_v0;

    var_v0 = 0;
    if (D_00697C34 == 0) {
        temp_s0 = player_getCharacter();
        playerFile_make(sp, &D_00712A68, temp_s0, player_getCostume(), &D_00712A88);
        {
            /* matching device: stage the value before releasing a0. */
            register __typeof__(temp_v0) staged asm("a0") = (s32)_Znwj(0x120);

            temp_v0 = staged;
        }
        BusterEntity_construct(temp_v0, *M2C_FIELD(arg0, s32 **, 4), sp, arg1, arg2, arg3, fparg0, fparg1);
        var_v0 = temp_v0;
    }
    return var_v0;
}
