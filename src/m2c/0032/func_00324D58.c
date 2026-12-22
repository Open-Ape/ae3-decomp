#include "common.h"
#include "m2c_macros.h"

void **func_00221644();   /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
s32 func_00350784();                             /* extern */
extern s64 D_006A2F28;

void func_00324D58(void *arg0) {
    s64 temp_t6;
    s128 sp[5];
    void **temp_v0;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x20);

    if (M2C_FIELD(temp_t7, u8 *, 0x47D) == 0) {
        if (func_00350784(temp_t7 + 0x300) != 0) {
            temp_t6 = D_006A2F28++;
            sp[0] = 0;
            sp[1] = 0;
            M2C_FIELD(sp, f32 *, 32) = 10.0f;
            sp[3] = 0;
            M2C_FIELD(sp, s64 *, 64) = temp_t6;
            temp_v0 = func_00221644();
            M2C_FIELD(*temp_v0, s32 (**)(void **, s32, s32, void *), 0x18)(temp_v0, 0, 0, sp);
        }

    }
}
