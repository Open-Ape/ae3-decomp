#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635488;
void func_0039CD40(void *, s32);

void func_0039D168(void *self)
{
    switch (M2C_FIELD(self, s32 *, 0x968)) {
    case 1:
        if (M2C_FIELD(self, f32 *, 0x994) > 0.0f) {
            M2C_FIELD(self, f32 *, 0x994) -= D_00635488;
            if (M2C_FIELD(self, f32 *, 0x994) < 0.0f) {
                M2C_FIELD(self, f32 *, 0x994) = 0.0f;
                M2C_FIELD(M2C_FIELD(self, void **, 0x8D0), _Bool *, 0x11D) = 0;
            }
        }
        break;
    case 2:
        if (M2C_FIELD(self, f32 *, 0x994) > 0.0f) {
            M2C_FIELD(self, f32 *, 0x994) -= D_00635488;
            if (M2C_FIELD(self, f32 *, 0x994) < 0.0f) {
                func_0039CD40(self, 3);
                M2C_FIELD(self, f32 *, 0x994) = 0.0f;
                M2C_FIELD(M2C_FIELD(self, void **, 0x8D0), _Bool *, 0x11D) = 0;
            }
        }
        break;
    /* matching device: keep the idle state explicit in the switch. */
    case 3:
        break;
    }
}
