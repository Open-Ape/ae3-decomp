#include "common.h"
#include "m2c_macros.h"
typedef struct {
    s128 a, b;
} Name;
Name Octaword_fromText(const char *);
s32 func_00362178(const void *);
extern M2C_UNK D_006DEAF8;
void func_004D40C4(void *arg0) {
    Name name;
    s32 step;
    s32 count;
    s32 offset;
    s32 i;
    void *entry;
    M2C_FIELD(arg0, s32 *, 0x6C) = (step = (M2C_FIELD(arg0, s32 *, 0x6C)) + 1);
    if (step == 5) {
        name = Octaword_fromText((const char *)&D_006DEAF8);
        func_00362178(&name);
    }
    count = M2C_FIELD(arg0, s32 *, 0x7C);
    M2C_FIELD(arg0, f32 *, 0x68) = 2.0f;
    i = 0;
    if (count > i) {
        do {
            offset = i;
            offset = offset * 2;
            i += 1;
            entry = (M2C_FIELD(arg0, u8 **, 0x74)) +
                    ((*((s16 *)(offset + (M2C_FIELD(arg0, s32 *, 0x78))))) * 0x180);
            s32 valid = (u32)(M2C_FIELD(entry, s32 *, 0x2C) - 10) < 2U;

            if ((u8)valid) {
                M2C_FIELD(entry, f32 *, 0x16C) = 2.0f;
            }
        } while (i < count);
    }
}
