#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { u8 pad[0x20]; u8 a20[0x90]; v4si qB0; v4si qC0; s32 hD0; s32 hD4; s32 hD8; u8 pad2[8]; s32 hE4; s32 hE8; u8 bEC; } X;
typedef struct { u8 pad[4]; X *x; } S;
void func_0017DB94(void *, s128 *);

s32 func_001843A4(S *p, v4si *a, v4si *b) {
    X *x = p->x;
    if (x->bEC == 0 || x->hD4 >= x->hD8) {
        return 0;
    }
    x->qB0 = *a;
    x->hE8 = 0;
    /* matching device: keep the preceding field store visible. */
    __asm__("" : "+m"(x->hE8));
    x->hE4 = 0;
    x->qC0 = *b;
    x->hD0 = 0;
    func_0017DB94(x->a20, (s128 *)a);
    return 1;
}
