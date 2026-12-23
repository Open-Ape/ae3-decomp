#include "common.h"
#include "m2c_macros.h"

int func_00221644(void);
s32 func_00221668(s32);
void func_0028552C(void *, s128, f32, void *, u8);
void func_0044BE94(void *);
extern s128 D_006BF0A0;

void func_00475270(void *arg0) {
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 temp_t7;
    s32 var_s1;
    s32 temp_v0_3;
    void **temp_v0;
    void **temp_v0_2;

    if ((M2C_FIELD(arg0, u8 *, 0x129) != 0) && (M2C_FIELD(arg0, u8 *, 0x128) != 1)) {
        f32 radius = M2C_FIELD(arg0, f32 *, 0x274);
        s128 pos = M2C_FIELD(arg0, s128 *, 0x230);
        void *owner = M2C_FIELD(arg0, void **, 0x124);
        var_s1 = 0;
        func_0028552C(sp, pos, radius, owner, 4);
        if (M2C_FIELD(sp, s32 *, 0x4) > 0) {
loop_3:
            temp_t7 = var_s1 * 8;
            var_s1 += 1;
            if ((func_00221668(*(s32 *)(temp_t7 + M2C_FIELD(sp, s32 *, 0x0))) == 0) ||
                (temp_v0 = (void **)func_00221644(),
                 temp_v0_2 = M2C_FIELD(*(s32 *)temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006BF0A0),
                 temp_v0_3 = M2C_FIELD(*(s32 *)temp_v0_2, s32 (**)(void **, M2C_UNK, M2C_UNK, s32), 0x10)(temp_v0_2, 1, 1, M2C_FIELD(arg0, s32 *, 0x13C)),
                 M2C_FIELD(arg0, u8 *, 0x128) = temp_v0_3,
                 ((temp_v0_3 & 0xFF) != 1))) {
                if (var_s1 < M2C_FIELD(sp, s32 *, 0x4)) {
                    goto loop_3;
                }
            }
        }
        func_0044BE94(sp);
    }
}
