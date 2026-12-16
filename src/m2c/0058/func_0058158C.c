#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;

void func_001656F4();
void func_002080D4();
s32 func_00323F70();
s32 func_00344E14();
s32 func_00351218();
extern const Pair D_00709E38;

s32 func_0058158C(void *arg0) {
    s32 temp_t7;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    if (func_00344E14(temp_s1) != 0) {
        M2C_FIELD(arg0, Pair *, 0x2C) = D_00709E38;
        return func_00351218(arg0);
    }
    if ((M2C_FIELD(arg0, u8 *, 0x73) != 0) && (func_00323F70(M2C_FIELD(temp_s1, s32 *, 4)) == 0)) {
        temp_t7 = M2C_FIELD(arg0, s32 *, 0x68) - 1;
        M2C_FIELD(arg0, s32 *, 0x68) = temp_t7;
        if ((temp_t7 == 0) && (M2C_FIELD(arg0, u8 *, 0x71) == 0)) {
            func_002080D4();
            M2C_FIELD(arg0, _Bool *, 0x71) = 1U;
            func_001656F4(1);
        }
    }
    return 0;
}
