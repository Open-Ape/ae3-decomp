/* matching device: -fno-gcse keeps the list lookup inside the loop. */
#include "common.h"
#include "m2c_macros.h"

void func_002BFC88(s32, s128, s128, u32, u32);
void func_002BFCB0(s32);
s32 func_00352DA4(void *, s32);

/* The entry list and position are inferred from their offsets and access widths. */
void func_00585678(void *self)
{
    if (M2C_FIELD(self, s32 *, 0x6C)) {
        s128 pos = M2C_FIELD(self, s128 *, 0x80);
        void *selected = NULL;
        u32 color = 0xFFFF3000;
        void *list = self + 0x38;
        int count = M2C_FIELD(self, s32 *, 0x40);
        int i;
        if (count > 0) {
            i = 0;
            do {
                void *entry = M2C_FIELD(list, void ***, 4)[i++];
                f32 value = M2C_FIELD(entry, f32 *, 0x70);
                if (value > 0.0f && value < 0.2f) {
                    selected = entry;
                    break;
                }
            } while (i < count);
            if (!selected)
                selected = (void *)func_00352DA4(self + 0x38, 0);
        }
        if (selected) {
            pos = M2C_FIELD(selected, s128 *, 0x20);
            color = 0xFF5020FF;
        }
        func_002BFC88(M2C_FIELD(self, s32 *, 0x6C), M2C_FIELD(self, s128 *, 0x70), pos, color, 0x80FF2010);
        func_002BFCB0(M2C_FIELD(self, s32 *, 0x6C));
    }
}
