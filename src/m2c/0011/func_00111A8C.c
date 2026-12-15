#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { v4si a; v4si b; } L;
typedef struct { void *vt; u8 pad[0x5C]; v4si q60; v4si q70; } T;
extern u8 D_006305E0;
extern char D_006BCBB0[];
extern u8 D_006A43B8[];
void *_Znwj(u32);
void func_0020AE70(T *, const char *, s32, L *, s32);

s32 func_00111A8C(const L *pl) {
    T *t;
    L l;
    D_006305E0 = 0;
    t = _Znwj(0x80);
    l = *pl;
    func_0020AE70(t, D_006BCBB0, 0x80, &l, 6);
    t->q60 = l.a;
    t->vt = D_006A43B8;
    t->q70 = l.b;
    return 0;
}
