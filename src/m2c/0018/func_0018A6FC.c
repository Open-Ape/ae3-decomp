#include "common.h"

typedef struct { void *vt; u8 pad[0xC]; u128 q; s32 a; s32 r; } L;
extern char D_006AAA10[], D_006AAA58[];
extern s32 D_00649D60;
void func_0027242C(s32, L *);
void func_004C2D0C(L *);
void func_004C28E8(L *);

s32 func_0018A6FC(u128 *key, s32 a, u8 flag) {
    L l;
    s32 r;
    l.a = a;
    l.vt = D_006AAA10;
    l.q = *key;
    l.r = 0;
    func_0027242C(D_00649D60, &l);
    if (flag) func_004C2D0C(&l);
    r = l.r;
    l.vt = D_006AAA58;
    func_004C28E8(&l);
    return r;
}
