#include "common.h"
#include "m2c_macros.h"

void func_00362CD4(s32);
s32 func_0035E678(u32, s32);
s32 func_00368354(void);
void func_00362DA4(void *, f32);
extern u8 D_006354FB;
extern void *D_006477E8;

void func_00203C48(void) {
    s32 temp_a0;
    s32 temp_t6;
    s32 temp_v0;
    void *temp_s0;

    if (D_006354FB == 0) {
        if (M2C_FIELD(D_006477E8, s32 *, 4) == 5) {
            temp_t6 = M2C_FIELD(D_006477E8, s32 *, 0);
            if (temp_t6 == 0) {
                func_00362CD4(M2C_FIELD(D_006477E8, s32 *, 0x38));
            } else if (temp_t6 == 2) {
                temp_a0 = M2C_FIELD(D_006477E8, s32 *, 0x48);
                if (temp_a0 >= 0) {
                    func_0035E678(temp_a0, 0);
                }
            }
            temp_s0 = D_006477E8;
            if (M2C_FIELD(temp_s0, s32 *, 0) != 1) {
                temp_v0 = func_00368354();
                M2C_FIELD(temp_s0, s32 *, 0x40) = temp_v0;
                func_00362DA4((void *)temp_v0, 1.0f);
            }
            M2C_FIELD(D_006477E8, s32 *, 4) = 6;
        }
    }
}
