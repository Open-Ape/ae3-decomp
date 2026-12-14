#include "common.h"

/* Virtual slot 16 of the class with vtable D_006A7CB0: forwards to the member at 0xA0 with this as its
   base at 0x90. */
struct Base_006A7CB0 { u8 bytes[16]; };
struct Data_006A7CB0 { u8 bytes[16]; };
extern "C" void func_0018CFD4(Data_006A7CB0 *, Base_006A7CB0 *, void *, int, int, const u128 &);

struct C_006A7CB0_Head { u8 pad[0x90]; };
struct C_006A7CB0_State : C_006A7CB0_Head, Base_006A7CB0 { Data_006A7CB0 data; };
struct C_006A7CB0 : C_006A7CB0_State {
    void vf16(void *ctx, int a, int b, u128 value);
};

void C_006A7CB0::vf16(void *ctx, int a, int b, u128 value)
{
    Base_006A7CB0 *base = this;
    func_0018CFD4(&data, base, ctx, a, b, value);
}
