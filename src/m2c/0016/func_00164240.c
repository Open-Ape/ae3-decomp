#include "common.h"

typedef struct { u8 pad[0xB2]; u16 hB2; u8 pad2[0x6C]; void *h120; } S;
void func_001639D4(S *, u8);
void func_0049E720(void *);
void func_00163C08(S *);

void func_00164240(S *p, s32 k) {
    u8 m = k;
    if (p->hB2 != 0) {
        if (p->hB2 >= 2) {
            if (--p->hB2 == 0) {
                p->hB2 = 0;
                /* matching device: keep p live here. */
                __asm__ volatile("" : : "r"(p));
                func_001639D4(p, m);
                return;
            }
        } else {
            func_0049E720(p->h120);
            func_00163C08(p);
            return;
        }
    }
    func_001639D4(p, m);
}
