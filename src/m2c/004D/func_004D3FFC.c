#include "common.h"
#include "m2c_macros.h"

typedef struct {
    s128 a, b;
} Name;
Name Octaword_fromText(const char *);
s32 func_00362178(const void *);
extern const char D_006DEAF8[];

void func_004D3FFC(void *arg0) {
    Name name;
    s32 step;
    s32 count;
    s32 i;
    u8 *entry;

    step = ++M2C_FIELD(arg0, s32 *, 0x60);
    if (step == 5 || step == 2) {
        name = Octaword_fromText(D_006DEAF8);
        func_00362178(&name);
    }
    count = M2C_FIELD(arg0, s32 *, 0x7C);
    M2C_FIELD(arg0, f32 *, 0x5C) = 2.0f;
    for (i = 0; i < count; ++i) {
        s16 index = M2C_FIELD(arg0, s16 **, 0x78)[i];
        entry = M2C_FIELD(arg0, u8 **, 0x74) + index * 0x180;
        s32 valid = M2C_FIELD(entry, u32 *, 0x2C) < 3U;
        if ((u8)valid)
            M2C_FIELD(entry, f32 *, 0x16C) = 2.0f;
    }
}
