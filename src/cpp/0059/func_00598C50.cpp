#include "common.h"

struct Vec_00598C50 { u128 q; };
struct G_00598C50 {
    u8 pad[0xC0];
    Vec_00598C50 *a;
    Vec_00598C50 *b;
};
extern G_00598C50 *D_006971D8;
extern "C" void func_00353794(void *, u128, u128);

extern "C" void func_00598C50(u8 *self)
{
    G_00598C50 *g = D_006971D8;
    Vec_00598C50 *pb = g->b;
    Vec_00598C50 *pa = g->a;
    u128 b = pb->q;
    u128 a = pa->q;
    func_00353794(self + 0x50, a, b);
}
