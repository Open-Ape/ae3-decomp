#include "common.h"

/* Virtual slot 16 of the class with vtable D_006A7AE0: forwards to the member at 0x80 with this as its
   base at 0x70. */
struct Base_006A7AE0 { u8 bytes[16]; };
struct Data_006A7AE0 { u8 bytes[16]; };
extern "C" void func_0016FFD8(Data_006A7AE0 *, Base_006A7AE0 *, void *, int, int, const u128 &);

struct C_006A7AE0_Head { u8 pad[0x70]; };
struct C_006A7AE0_State : C_006A7AE0_Head, Base_006A7AE0 { Data_006A7AE0 data; };
struct C_006A7AE0 : C_006A7AE0_State {
    void vf16(void *ctx, int a, int b, u128 value);
};

void C_006A7AE0::vf16(void *ctx, int a, int b, u128 value)
{
    Base_006A7AE0 *base = this;
    func_0016FFD8(&data, base, ctx, a, b, value);
}
