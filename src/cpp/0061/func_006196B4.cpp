#include "common.h"

extern "C" void func_006197D8(void *);

struct Base {
    Base() { func_006197D8(this); }
    u8 pad[0x40];
};
struct E {
    int v;
    E() : v(0) {}
};
struct B_006196B4 : Base {
    int arr[3];
    f32 f4C;
    f32 f50;
    int f54;
    u8 b58;
    u8 pad59[0xF];
    int f68;
    B_006196B4();
};

B_006196B4::B_006196B4()
{
    int *q = arr;
    for (int i = 2; i >= 0; i--)
        *q++ = 0;
    f4C = 0;
    f50 = f4C;
    f54 = 0;
    b58 = 0;
    f68 = 0;
}
