#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 id; f32 value; s32 count; } Args;
s32 func_0033F41C(s32, const Args *);
f32 func_00344DC4();
extern void *D_00697154;

s32 func_0058BB6C(void *arg0) {
    Args args;
    s32 temp_s1;
    void *temp_t7;

    temp_s1 = M2C_FIELD(arg0, s32 *, 0x20);
    if (func_00344DC4(temp_s1) >= 37.0f) {
        temp_t7 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_t7, s32 *, 0x44) = 0;
        M2C_FIELD(M2C_FIELD(temp_t7, void **, 0x40), void (**)(void *), 4)(temp_t7 + 0x40);
        M2C_FIELD(D_00697154, _Bool *, 0x80) = 0;
    }
    args.id = 0x3D;
    args.value = 50.0f;
    args.count = 8;
    return func_0033F41C(temp_s1, &args);
}
