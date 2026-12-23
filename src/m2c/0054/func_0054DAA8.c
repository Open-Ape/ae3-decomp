#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
extern u8 D_00699D38[];
extern const char D_006FC8E8[], D_006FCA10[], D_006FCA20[];
void *func_0038AA78(void *, s32);
Name Octaword_fromText(const char *);
s32 func_00362178(const Name *);

s32 func_0054DAA8(void *self)
{
    Name key;
    void *pad = D_00699D38;
    void *menu = self + 0x580;

    if ((s32)func_0038AA78(pad, 0) == 4) {
        key = Octaword_fromText(D_006FCA10);
        func_00362178(&key);
        M2C_FIELD(self, s32 *, 0x60C) = 1;
    } else if ((s32)func_0038AA78(pad, 0) == 3) {
        key = Octaword_fromText(D_006FCA10);
        func_00362178(&key);
        M2C_FIELD(self, s32 *, 0x60C) = 0;
    } else if ((s32)func_0038AA78(pad, 0) == 5) {
        if (M2C_FIELD(self, s32 *, 0x60C) == 0)
            key = Octaword_fromText(D_006FC8E8);
        else
            key = Octaword_fromText(D_006FCA20);
        func_00362178(&key);
        return M2C_FIELD(menu, s32 *, 0x8C);
    } else if ((s32)func_0038AA78(pad, 0) == 6) {
        key = Octaword_fromText(D_006FCA20);
        func_00362178(&key);
        return 1;
    }
    return -1;
}
