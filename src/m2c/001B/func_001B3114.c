#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { v4si a; v4si b; } L;
typedef struct { s32 x; s32 y; s32 z; s32 w; } R;
typedef struct { u8 pad[0x40]; v4si q40; } Q;
typedef struct { u8 pad[4]; Q *q; u8 pad2[8]; f32 f10; u8 pad3[0xC]; v4si q20; } S;
extern L D_006D5390;
void func_0027651C(Q *, s32);
void func_00165578(R *, L *, v4si);

s32 func_001B3114(S *p) {
    R out;
    L first;
    L copy;
    v4si q;
    func_0027651C(p->q, 0);
    q = p->q->q40;
    p->q20 = q;
    copy = D_006D5390;
    first = copy;
    func_00165578(&out, &first, q);
    p->f10 = 1.0f;
    return 1;
}
