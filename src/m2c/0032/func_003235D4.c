#include "common.h"
#include "m2c_macros.h"
void *_Znaj(unsigned);
extern f32 D_00635484;
extern M2C_UNK D_006B1CB8;

void func_003235D4(void *arg0, s32 arg1, u32 arg2) {
    s32 *element;
    u32 count;
    u32 index;
    void *self;
    void *array;

    M2C_FIELD(arg0, s32 *, 4) = arg1;
    self = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1CB8;
    count = arg2;
    M2C_FIELD(self, u32 *, 8) = arg2;
    array = self + 8;
    M2C_FIELD(self, void **, 0xC) = _Znaj(arg2 * 4);
    if (count != 0) {
        element = M2C_FIELD(array, s32 **, 4);
        index = 0;
        do {
            *element = 0;
            index += 1;
            element++;
        } while (index < count);
    }
    f32 rate = D_00635484;
    M2C_FIELD(self, void **, 0x14) = 0;
    M2C_FIELD(self, s32 *, 0x10) = 0xE;
    M2C_FIELD(self, f32 *, 0x18) = 0.0f;
    M2C_FIELD(self, f32 *, 0x20) = 0.0f;
    M2C_FIELD(self, f32 *, 0x24) = 0.0f;
    M2C_FIELD(self, f32 *, 0x28) = 0.0f;
    M2C_FIELD(self, s32 *, 0x2C) = (s32) (rate * 60.499996f * 0.016666666f);
}
