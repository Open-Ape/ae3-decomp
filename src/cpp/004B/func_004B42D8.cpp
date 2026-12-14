#include "common.h"

/* Virtual slot 16 of the class with vtable D_006A7D08: forwards to the member at 0xB0 with this as its
   base at 0xA0. */
struct Base_006A7D08 { u8 bytes[16]; };
struct Data_006A7D08 { u8 bytes[16]; };
extern "C" void func_001A2A24(Data_006A7D08 *, Base_006A7D08 *, void *, int, int, const u128 &);

struct C_006A7D08_Head { u8 pad[0xA0]; };
struct C_006A7D08_State : C_006A7D08_Head, Base_006A7D08 { Data_006A7D08 data; };
struct C_006A7D08 : C_006A7D08_State {
    void vf16(void *ctx, int a, int b, u128 value);
};

void C_006A7D08::vf16(void *ctx, int a, int b, u128 value)
{
    Base_006A7D08 *base = this;
    func_001A2A24(&data, base, ctx, a, b, value);
}
