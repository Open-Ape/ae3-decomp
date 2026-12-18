#include "common.h"
#include "m2c_macros.h"

void func_0027651C(void *, s32);
void func_002767F4(void *);
s32 func_00276B68(void *, const void *, s32, s32, f32);
void func_00277118(void *, u32, f32);
f32 func_002773D4(void *, s32, s32);

/* The paired calls use adjacent model pointers and names 32 bytes apart. */
void func_002D53A4(void *self, const void *data)
{
    void *first = M2C_FIELD(self, void **, 0xF0);
    void *second;
    void **p;
    /* matching device: reuse the saved data register for the loop counter. */
    register s32 i asm("s2");

    M2C_FIELD(self, s128 *, 0xC0) = M2C_FIELD(data, const s128 *, 0x40);
    M2C_FIELD(self, s128 *, 0xA0) = M2C_FIELD(data, const s128 *, 0x60);
    M2C_FIELD(self, s128 *, 0xB0) = M2C_FIELD(data, const s128 *, 0x70);
    M2C_FIELD(self, s128 *, 0x80) = M2C_FIELD(data, const s128 *, 0x80);
    M2C_FIELD(self, s128 *, 0x90) = M2C_FIELD(data, const s128 *, 0x90);
    if (func_00276B68(first, data, 1, 0, 0.0f))
        func_002767F4(first);
    func_002773D4(first, 0, 0);
    func_00277118(M2C_FIELD(self, void **, 0xF0), 0, 0.33f);

    second = M2C_FIELD(self, void **, 0xF4);
    if (func_00276B68(second, data + 0x20, 1, 0, 0.0f))
        func_002767F4(second);
    p = self + 0xF8;
    func_002773D4(second, 0, 0);
    func_00277118(M2C_FIELD(self, void **, 0xF4), 0, 0.33f);
    i = 4;
    do {
        func_0027651C(*p, 0);
        p++;
        i--;
    } while (i >= 0);
}
