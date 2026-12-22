#include "common.h"
#include "m2c_macros.h"

void **func_00221644();                             /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK func_00575F18();                    /* extern */
extern s128 D_00708250;

void func_003168D0(s32 *arg0) {
    void **temp_v0;
    void **temp_v0_2;

    temp_v0 = func_00221644();
    temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_00708250);
    func_00575F18(*arg0, M2C_FIELD(*temp_v0_2, s32 (**)(void **), 4)(temp_v0_2));
}
