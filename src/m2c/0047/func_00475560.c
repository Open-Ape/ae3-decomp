#include "common.h"
#include "m2c_macros.h"

void func_0010CD14(void **);
void func_0010D080(void *, s128);
void func_0010D0BC(void *, s128);
int func_00221644(void);
s32 func_00221668(s32);
void func_0028552C(void *, s128, f32, void *, u8);
void func_0044BE94(void *);
extern s128 D_006BF0A0;

void func_00475560(void *arg0) {
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 temp_t7;
    s32 var_s3;
    u8 temp_s1;
    void **temp_v0;
    void **temp_v0_2;
    void **temp_s0;

    func_0028552C(sp, M2C_FIELD(arg0, s128 *, 0xF0), M2C_FIELD(arg0, f32 *, 0x12C), 0, 4);
    var_s3 = 0;
    if (M2C_FIELD(sp, s32 *, 0x4) > 0) {
        do {
            temp_t7 = var_s3 * 8;
            var_s3 += 1;
            if (func_00221668(*(s32 *)(temp_t7 + M2C_FIELD(sp, s32 *, 0x0))) != 0) {
                temp_v0 = (void **)func_00221644();
                temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006BF0A0);
                temp_s1 = M2C_FIELD(*temp_v0_2, s32 (**)(void **, M2C_UNK, M2C_UNK, s32), 0x10)(temp_v0_2, 1, 1, M2C_FIELD(arg0, s32 *, 0x130)) & 0xFF;
                if (temp_s1 == 1) {
                    temp_s0 = arg0 + 0x220;
                    func_0010D080(temp_s0, M2C_FIELD(arg0, s128 *, 0xF0));
                    func_0010D0BC(temp_s0, M2C_FIELD(arg0, s128 *, 0x100));
                    func_0010CD14(temp_s0);
                    M2C_FIELD(arg0, s8 *, 0x128) = temp_s1;
                    M2C_FIELD(arg0, _Bool *, 0x12A) = 0;
                }
            }
        } while (var_s3 < M2C_FIELD(sp, s32 *, 0x4));
    }
    func_0044BE94(sp);
}
