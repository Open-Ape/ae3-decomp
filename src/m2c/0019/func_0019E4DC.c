#include "common.h"

typedef struct { u8 pad[0x6F0]; s32 h6F0; u8 pad2[0x1EC]; u8 a8E0[4]; } S;
void func_0018887C(void *);

void func_0019E4DC(S *p) {
    s32 i;
    for (i = 0; i < p->h6F0; i++) {
    }
    func_0018887C(p->a8E0);
    p->h6F0 = 0;
}
