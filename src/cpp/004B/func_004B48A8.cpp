#include "common.h"

/* Virtual slot 16 of the class with vtable D_006A7C58: forwards to the member at 0xA0 with this as its
   base at 0x90. */
struct Base_006A7C58 { u8 bytes[16]; };
struct Data_006A7C58 { u8 bytes[16]; };
extern "C" void func_00191678(Data_006A7C58 *, Base_006A7C58 *, void *, int, int, const u128 &);

struct C_006A7C58_Head { u8 pad[0x90]; };
struct C_006A7C58_State : C_006A7C58_Head, Base_006A7C58 { Data_006A7C58 data; };
struct C_006A7C58 : C_006A7C58_State {
    void vf16(void *ctx, int a, int b, u128 value);
};

void C_006A7C58::vf16(void *ctx, int a, int b, u128 value)
{
    Base_006A7C58 *base = this;
    func_00191678(&data, base, ctx, a, b, value);
}
