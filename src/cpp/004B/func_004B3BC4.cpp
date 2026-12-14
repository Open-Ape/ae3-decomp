#include "common.h"

/* Virtual slot 5 of the class with vtable D_006A7E18: forwards to the member at 0xB0 with this as its
   base at 0xA0. */
struct Base_006A7E18 { u8 bytes[16]; };
struct Data_006A7E18 { u8 bytes[16]; };
extern "C" void func_001B43A4(Data_006A7E18 *, Base_006A7E18 *, void *, int, int, const u128 &);

struct C_006A7E18_Head { u8 pad[0xA0]; };
struct C_006A7E18_State : C_006A7E18_Head, Base_006A7E18 { Data_006A7E18 data; };
struct C_006A7E18 : C_006A7E18_State {
    void vf5(void *ctx, int a, int b, u128 value);
};

void C_006A7E18::vf5(void *ctx, int a, int b, u128 value)
{
    Base_006A7E18 *base = this;
    func_001B43A4(&data, base, ctx, a, b, value);
}
