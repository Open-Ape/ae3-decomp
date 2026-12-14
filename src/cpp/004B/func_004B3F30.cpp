#include "common.h"

/* Virtual slot 16 of the class with vtable D_006A7DB0: forwards to the member at 0xB0 with this as its
   base at 0xA0. */
struct Base_006A7DB0 { u8 bytes[16]; };
struct Data_006A7DB0 { u8 bytes[16]; };
extern "C" void func_0019E7B4(Data_006A7DB0 *, Base_006A7DB0 *, void *, int, int, const u128 &);

struct C_006A7DB0_Head { u8 pad[0xA0]; };
struct C_006A7DB0_State : C_006A7DB0_Head, Base_006A7DB0 { Data_006A7DB0 data; };
struct C_006A7DB0 : C_006A7DB0_State {
    void vf16(void *ctx, int a, int b, u128 value);
};

void C_006A7DB0::vf16(void *ctx, int a, int b, u128 value)
{
    Base_006A7DB0 *base = this;
    func_0019E7B4(&data, base, ctx, a, b, value);
}
