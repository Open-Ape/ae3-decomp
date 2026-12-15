#include "common.h"

typedef struct { s32 h0; s32 h4; s32 h8; s32 hC; s32 h10; s32 h14; u8 a18[0x10]; } T;
typedef struct { T *t; } S;
void *_Znwj(u32);
void func_004D011C(void *);
void func_004CFBBC(T *, s32);
void func_001F25D0(S *, s32);

void func_001F2464(S *p) {
    /* matching device: unused local, reserves the retail 16-byte stack area */
    u8 tmp[16];
    T *t = _Znwj(40);
    t->h0 = 0;
    t->h4 = 0;
    t->h8 = 0;
    t->hC = 0;
    t->h10 = 0;
    t->h14 = 0;
    func_004D011C(t->a18);
    func_004CFBBC(t, 0);
    p->t = t;
    func_001F25D0(p, 2);
}
