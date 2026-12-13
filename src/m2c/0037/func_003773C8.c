#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635488;
extern u8 D_006999A0;
extern f32 D_006999A4;

void func_003773C8(void) {
    f32 temp_f1;
    f32 temp_f1_2;

    if (D_006999A0 != 0) {
        temp_f1 = D_006999A4 - (2.0f * D_00635488);
        D_006999A4 = temp_f1;
        if (temp_f1 < 0.0f) {
            D_006999A4 = 0.0f;
        }
        D_006999A0 = 0;
        return;
    }
    temp_f1_2 = D_006999A4 + (2.0f * D_00635488);
    D_006999A4 = temp_f1_2;
    if (temp_f1_2 > 1.0f) {
        D_006999A4 = 1.0f;
    }
}
