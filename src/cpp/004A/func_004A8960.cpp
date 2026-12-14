#include "common.h"

/* Virtual slot 5 of the class with vtable D_006A7B70: forwards to the member at 0x70 with this as its
   base at 0x60. */
struct Base_006A7B70 { u8 bytes[16]; };
struct Data_006A7B70 { u8 bytes[16]; };
extern "C" void func_001A84F0(Data_006A7B70 *, Base_006A7B70 *, void *, int, int, const u128 &);

struct C_006A7B70_Head { u8 pad[0x60]; };
struct C_006A7B70_State : C_006A7B70_Head, Base_006A7B70 { Data_006A7B70 data; };
struct C_006A7B70 : C_006A7B70_State {
    void vf5(void *ctx, int a, int b, u128 value);
};

void C_006A7B70::vf5(void *ctx, int a, int b, u128 value)
{
    Base_006A7B70 *base = this;
    func_001A84F0(&data, base, ctx, a, b, value);
}
