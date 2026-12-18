#include "common.h"
#include "m2c_macros.h"

void *func_00323018(void *);
void *func_00323094(s32, u8);
s32 func_003439A0(void *, s32);
s32 func_00344C58(void *);
s32 func_00344CAC(void *);
s32 func_00344CF4(void *);

void *func_00580CB0(void *self) {
    void *result = 0;
    void *owner = M2C_FIELD(self, void **, 0x20);
    if (!(M2C_FIELD(owner, s32 *, 0x48C) & 0x1000)) {
        if (func_003439A0(owner, 19)) {
            result = func_00323018(owner);
        } else {
            void *p = M2C_FIELD(self, void **, 0x38);
            p = M2C_FIELD(p, void **, 4);
            p = M2C_FIELD(p, void **, 0x41C);
            if (M2C_FIELD(p, s32 *, 0xD8) >= 2) {
                result = func_00323094((s32)owner, 1);
            } else if (func_00344CF4(owner) || func_00344CAC(owner) || func_00344C58(owner)) {
                result = func_00323094((s32)owner, 0);
            }
        }
    }
    return result;
}
