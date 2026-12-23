#include "common.h"
#include "m2c_macros.h"

void func_0010CD14(void **);
void func_0010D080(void *, s128);
void func_002855C4(void *, s128, s128, void *, u8);
void func_0044BE94();

void boss_Laser_006A50C8_interact(void *arg0) {
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 (*temp_v0)(void **, void *, s32, void *);
    s32 temp_a2;
    s32 temp_s1;
    s32 var_s3;
    void **temp_a0;
    void **temp_s0;
    void *temp_t7;

    func_002855C4((sp + 0x0), M2C_FIELD(arg0, s128 *, 0x130), M2C_FIELD(arg0, s128 *, 0x140), M2C_FIELD(arg0, void **, 0x15C), 4);
    var_s3 = 0;
    if (M2C_FIELD(sp, s32 *, 0x4) > 0) {
        do {
            temp_s1 = var_s3 * 8;
            temp_t7 = (void *)(temp_s1 + M2C_FIELD(sp, s32 *, 0));
            temp_a0 = M2C_FIELD(temp_t7, void ***, 0);
            temp_a2 = M2C_FIELD(temp_t7, s32 *, 4);
#ifndef VERSION_SCPS_15096
            M2C_FIELD(arg0, s128 *, 0x160) = (s128) M2C_FIELD(arg0, s128 *, 0x100);
#endif
            temp_v0 = M2C_FIELD(*temp_a0, s32 (**)(void **, void *, s32, void *), 0x18);
            var_s3 += 1;
            if ((temp_v0(temp_a0, arg0, temp_a2, arg0 + 0x160) ^ 1) == 0) {
                temp_s0 = arg0 + 0x460;
                func_0010D080(temp_s0, M2C_FIELD(*(void **)((void *)(temp_s1 + M2C_FIELD(sp, s32 *, 0))), s128 *, 0x30));
                func_0010CD14(temp_s0);
            }
        } while (var_s3 < M2C_FIELD(sp, s32 *, 0x4));
    }
    func_0044BE94((sp + 0x0));
}
