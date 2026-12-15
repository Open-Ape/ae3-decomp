#include "common.h"

typedef struct { void *h0; } S;
s32 func_0037052C(void *);
void *func_003704E8(void *);
void func_0035C5A0(void *);

s32 func_0018C1CC(S *p) {
    if ((u8)func_0037052C(p->h0) == 0) {
        return 0;
    }
    func_003704E8(p->h0);
    func_0035C5A0(func_003704E8(p->h0));
    return 1;
}
