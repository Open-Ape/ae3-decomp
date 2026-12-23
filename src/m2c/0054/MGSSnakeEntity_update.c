#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002782E0(s32);
void Octaword_fromText(void *, void *);
f32 func_0054F360(void *, s32, f32);
extern f32 D_00635488;
extern M2C_UNK D_006FCED0;

void MGSSnakeEntity_update(void *arg0) {
    u8 sp[32];
    f32 temp_f1;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x88);
    if (temp_f1 <= 0.0f) {
        Octaword_fromText(sp, &D_006FCED0);
        func_0054F360(arg0, (s32) sp, 1.0f);
    } else {
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (temp_f1 - D_00635488);
    }
    func_002782E0(M2C_FIELD(arg0, s32 *, 0x80));
}
