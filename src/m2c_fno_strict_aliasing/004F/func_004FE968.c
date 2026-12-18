/* matching device: -fno-strict-aliasing preserves the scalar and quadword copy order. */
#include "common.h"
#include "m2c_macros.h"
void func_00240D1C(void *, void *);
extern M2C_UNK D_006AEB98;

/* The four quadwords precede a subobject copied by 00240D1C. */
void func_004FE968(void *self, void *source)
{
    void *dst = self;
    void *tail = source + 0x60;
    /* matching device: clear the word using the saved destination. */
    asm("" : "+r"(dst));
    u8 previous = M2C_FIELD(self, u8 *, 0x10);
    M2C_FIELD(dst, s32 *, 4) = 0;
    /* matching device: keep the byte copies after the clear. */
    asm("");
    M2C_FIELD(self, u8 *, 0x10) = previous;
    M2C_FIELD(self, u8 *, 0x11) = previous;
    M2C_FIELD(dst, s128 *, 0x20) = M2C_FIELD(source, s128 *, 0x20);
    M2C_FIELD(dst, s128 *, 0x30) = M2C_FIELD(source, s128 *, 0x30);
    M2C_FIELD(dst, M2C_UNK **, 0) = &D_006AEB98;
    M2C_FIELD(dst, s128 *, 0x40) = M2C_FIELD(source, s128 *, 0x40);
    M2C_FIELD(dst, s128 *, 0x50) = M2C_FIELD(source, s128 *, 0x50);
    func_00240D1C(self + 0x60, tail);
    M2C_FIELD(dst, u8 *, 0x11) = 0;
    M2C_FIELD(dst, u8 *, 0x10) = 0xFF;
}
