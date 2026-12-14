#include "common.h"

/* Virtual slot 5 of the class with vtable D_006A7E78: forwards to the member at 0xA0 with this as its
   base at 0x90. */
struct Base_006A7E78 { u8 bytes[16]; };
struct Data_006A7E78 { u8 bytes[16]; };
extern "C" void func_00196A04(Data_006A7E78 *, Base_006A7E78 *, void *, int, int, const u128 &);

struct C_006A7E78_Head { u8 pad[0x90]; };
struct C_006A7E78_State : C_006A7E78_Head, Base_006A7E78 { Data_006A7E78 data; };
struct C_006A7E78 : C_006A7E78_State {
    void vf5(void *ctx, int a, int b, u128 value);
};

void C_006A7E78::vf5(void *ctx, int a, int b, u128 value)
{
    Base_006A7E78 *base = this;
    func_00196A04(&data, base, ctx, a, b, value);
}
