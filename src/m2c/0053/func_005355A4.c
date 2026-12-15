#include "common.h"
#include "m2c_macros.h"

void func_00252CA4();
void **func_00252E1C(void);
void func_00535508(void *);

s32 func_005355A4(void *self, s32 value) {
    s32 result = 0;
    if (M2C_FIELD(self, s32 *, 4) == 0) {
        if (M2C_FIELD(self, s32 *, 0xC) != value) {
            void **manager = func_00252E1C();
            func_00535508(self);
            M2C_FIELD(self, s32 *, 0xC) = value;
            func_00252CA4(manager, M2C_FIELD(self, s32 *, 8), value);
            M2C_FIELD(self, s32 *, 4) = 1;
        }
        result = 1;
    }
    return result;
}
