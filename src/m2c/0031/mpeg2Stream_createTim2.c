#include "common.h"
#include "m2c_macros.h"
s32 *getTexDb(void);
s32 TexDb_add();
void TexDb_uploadInBlocks();
s32 tim2_getSize(s32, s32);
void tim2_writeHeader(void *, s32, s32);
s32 MemoryManager_allocate();
int snprintf(char *, u32, const char *, ...);
extern s32 D_007090D0;
extern s32 D_00709108;
extern char D_00709118;

/* Makes an empty TIM2 picture in memory for the frames of a film and enters it into the texture database. */
s32 mpeg2Stream_createTim2(s32 arg0, s32 arg1, u8 arg2, s32 *arg3) {
    u8 sp[0x20];
    void *temp_v0;
    s32 *temp_v0_2;
    s32 temp_v0_3;
    s32 var_t7;

    temp_v0 = (void *)MemoryManager_allocate(tim2_getSize(arg0, arg1), &D_00709108, &D_007090D0);
    tim2_writeHeader(temp_v0, arg0, arg1);
    snprintf(sp, 0x20, &D_00709118, temp_v0);
    temp_v0_2 = getTexDb();
    temp_v0_3 = TexDb_add(temp_v0_2, sp, temp_v0, 0);
    *arg3 = temp_v0_3;
    var_t7 = 0;
    if (temp_v0_3 >= 0) {
        TexDb_uploadInBlocks(temp_v0_2, temp_v0_3, arg2);
        var_t7 = (s32)temp_v0;
    }
    return var_t7;
}
