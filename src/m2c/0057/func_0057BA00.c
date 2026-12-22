#include "common.h"
#include "m2c_macros.h"

s32 func_0021D898();                       /* extern */
void **func_00221644();                             /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
extern s32 D_00647B80;
extern s128 D_00708940;

void func_0057BA00(void *arg0) {
    void **temp_v0;
    void **temp_v0_2;

    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        M2C_FIELD(arg0, s32 *, 8) = 0;
        M2C_FIELD(arg0, u8 *, 5) = 1U;
        if (M2C_FIELD(arg0, u8 *, 4) == 0) {
            temp_v0 = func_00221644();
            temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_00708940);
            if (temp_v0_2 != NULL) {
                if (M2C_FIELD(*temp_v0_2, s32 (**)(void **, s32, void *, void *), 0x2C)(temp_v0_2, M2C_FIELD(arg0, s32 *, 0), arg0 + 0x20, arg0 + 0x10) & 0xFF) {
                    M2C_FIELD(arg0, s32 *, 8) = func_0021D898(D_00647B80, M2C_FIELD(arg0, s128 *, 0x10));
                }
            }
        }
    }
}
