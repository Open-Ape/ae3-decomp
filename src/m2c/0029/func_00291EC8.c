#include "common.h"

typedef struct { void *vt; u8 pad[0xC]; u128 q; s32 a; s32 r; } L;
extern char D_006AFB30[], D_006AFB60[];
extern s32 D_00649D60;
void func_0027242C(s32, L *);
void func_004C28E8(L *);

s32 func_00291EC8(u128 *key, s32 a) {
    L l;
    s32 r;
    l.a = a;
    l.vt = D_006AFB30;
    l.q = *key;
    l.r = 0;
    func_0027242C(D_00649D60, &l);
    r = l.r;
    l.vt = D_006AFB60;
    func_004C28E8(&l);
    return r;
}
