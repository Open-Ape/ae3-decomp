#include "common.h"
#include "m2c_macros.h"

void func_00108DE8(void *);
s128 func_0010D088(void *);
int func_00221644(void);
s32 func_00221668(s32);
void func_0028552C(void *, s128, f32, void *, u8);
void func_0044BE94(void *);
extern s128 D_006BF0A0;

void func_0046F09C(void *arg0) {
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 temp_t7;
    s32 var_s1;
    void **temp_v0;
    void **temp_v0_2;

    func_00108DE8(arg0 + 0xAE0);
    if (M2C_FIELD(arg0, s32 *, 0x58) == 0xB) {
        if (M2C_FIELD(arg0, u8 *, 0x1A3) == 1) {
            func_0028552C(sp, func_0010D088(M2C_FIELD(arg0, u8 **, 0x5F0) + 0x1C0), M2C_FIELD(arg0, f32 *, 0x580), arg0, 4);
            var_s1 = 0;
            if (M2C_FIELD(sp, s32 *, 0x4) > 0) {
                do {
                    temp_t7 = var_s1 * 8;
                    var_s1 += 1;
                    if (func_00221668(*(s32 *)(temp_t7 + M2C_FIELD(sp, s32 *, 0x0))) != 0) {
                        temp_v0 = (void **)func_00221644();
                        temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006BF0A0);
                        M2C_FIELD(*temp_v0_2, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, s32), 0x10)(temp_v0_2, 1, 1, M2C_FIELD(arg0, s32 *, 0x588));
                    }
                } while (var_s1 < M2C_FIELD(sp, s32 *, 0x4));
            }
            func_0044BE94(sp);
        }
    }
}
