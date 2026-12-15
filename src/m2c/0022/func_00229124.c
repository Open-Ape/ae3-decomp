#include "common.h"

typedef struct { u8 b[0x20]; } A;
typedef struct { u8 b[0x10]; } B;
extern s32 D_00647C38;
void func_0025D074(A *);
s32 func_0025D3CC(A *, s32);
void *_Znwj(u32);
void func_004ED150(void *, B *);
void func_004ED148(B *);

void func_00229124(void **out) {
    A a;
    B b;
    void *p;
    func_0025D074(&a);
    D_00647C38 = func_0025D3CC(&a, -1);
    p = _Znwj(0xC);
    func_004ED150(p, &b);
    func_004ED148(&b);
    *out = p;
}
