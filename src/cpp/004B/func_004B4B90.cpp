#include "common.h"

/* Virtual slot 5 of the class with vtable D_006A7C20: forwards to the member at 0x90 with this as its
   base at 0x80. */
struct Base_006A7C20 { u8 bytes[16]; };
struct Data_006A7C20 { u8 bytes[16]; };
extern "C" void func_0019B10C(Data_006A7C20 *, Base_006A7C20 *, void *, int, int, const u128 &);

struct C_006A7C20_Head { u8 pad[0x80]; };
struct C_006A7C20_State : C_006A7C20_Head, Base_006A7C20 { Data_006A7C20 data; };
struct C_006A7C20 : C_006A7C20_State {
    void vf5(void *ctx, int a, int b, u128 value);
};

void C_006A7C20::vf5(void *ctx, int a, int b, u128 value)
{
    Base_006A7C20 *base = this;
    func_0019B10C(&data, base, ctx, a, b, value);
}
