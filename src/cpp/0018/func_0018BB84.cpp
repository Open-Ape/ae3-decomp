#include "common.h"

struct Obj_0018BB84 {
    u8 pad[0x18];
};

extern "C" Obj_0018BB84 D_0063F1B0[2];
extern "C" void func_00319834(Obj_0018BB84 *);
extern "C" void func_0031986C(Obj_0018BB84 *);

extern "C" void func_0018BB84(s32 init, s32 prio)
{
    if (((prio ^ 0xFFFF) | (init ^ 1)) == 0) {
        Obj_0018BB84 *p = D_0063F1B0;
        s32 i = 1;
        do {
            func_00319834(p);
            i--;
            p++;
        } while (i != -1);
    }
    if (((prio ^ 0xFFFF) | init) == 0) {
        Obj_0018BB84 *base = D_0063F1B0;
        if (base != 0) {
            Obj_0018BB84 *p = base + 2;
        loop:
            if (p != D_0063F1B0) {
                --p;
                func_0031986C(p);
                goto loop;
            }
        }
    }
}
