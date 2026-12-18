#include "common.h"
#include "m2c_macros.h"

void func_0038EC34(void *, s32, f32, f32);

/* Ten part IDs at +8 correspond to the ten displacements starting at +0x30. */
void func_0053E5F8(void *self)
{
    s32 i = 0;
    do {
        void *model = *(void **)self;
        s32 offset = i * 4;
        void *row;
        f32 zero;

        /* matching device: form a separate address for the displacement before the call. */
        __asm__("addu %0,%1,%2" : "=r"(row) : "r"(offset), "r"(self));
        /* matching device: load the vertical offset after computing the row address. */
        __asm__("mtc1 $0,%0" : "=f"(zero) : "r"(row) : "memory");
        func_0038EC34(model, M2C_FIELD(self + offset, s32 *, 8), -M2C_FIELD(row, f32 *, 0x30), zero);
        f32 index = (f32)i;
        i++;
        M2C_FIELD(row, f32 *, 0x30) *= index * 0.006f + 0.86f;
    } while (i < 10);

    s32 frame = M2C_FIELD(self, s32 *, 0x58);
    if (frame >= 210) {
        f32 value = M2C_FIELD(self, f32 *, 0x5C) - 0.08f;
        M2C_FIELD(self, f32 *, 0x5C) = value;
        if (value <= 0.0f)
            M2C_FIELD(self, f32 *, 0x5C) = 0.0f;
    } else {
        M2C_FIELD(self, s32 *, 0x58) = frame + 1;
    }
}
