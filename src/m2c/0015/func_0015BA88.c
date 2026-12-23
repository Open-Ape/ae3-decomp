#include "common.h"

typedef struct {
    u8 b;
    u8 pad[15];
} Buf10;

typedef struct {
    u8 d[0x20];
} Buf20;

extern u8 D_006354E0;
extern u8 D_006354E1;
extern u8 D_006354EF;
extern u8 D_006354F0;
extern u8 D_006354F2;
extern u8 D_006354F5;
extern s32 D_00649DC4;

s32 func_003AFC08(Buf20 *);
s32 func_003B7A00(s32, Buf20 *);
s32 func_003B76D0(s32, s32);
u32 func_003B7740(s32, f32);
u64 *func_003AFE58(u64 *, u64, u64);
u64 func_003B1248(s32, s32, s32);
u64 *func_003B0A48(u64 *, u64, u64, u64);
void func_003B7798(s32, s32);
u8 *func_0015DA88(void);
s32 func_0015DAE0(Buf10 *, s32);
s32 func_0015DAD8(Buf10 *, s32, s32);
s32 func_0015DAD0(Buf10 *, s32);
s32 func_0015BDC8(s32 *);
s32 func_0015BF64(s32 *);

static inline u8 chk(u8 f) {
    u8 r = 0;
    if (f || D_006354E1) {
        r = !D_006354E0;
    }
    return r;
}

void func_0015BA88(s32 *a0, s32 a1) {
    Buf20 sb;
    Buf10 b;
    u64 *p;
    u64 x, y;
    s32 q, w;
    u8 *c;

    if (chk(D_006354F5)) {
        func_003AFC08(&sb);
        func_003B76D0(a1, func_003B7A00(a1, &sb));
        p = (u64 *)func_003B7740(a1, 0.0f);
        p = func_003AFE58(p, 0x47, 0x31001);
        p = func_003AFE58(p, 0x42, 0x42);
        w = 0x800 - D_00649DC4 / 2;
        x = func_003B1248(0x9000, (w + D_00649DC4) << 4, 0x2FFFFFF);
        y = func_003B1248(0x7000, w << 4, 0x2FFFFFF);
        p = func_003B0A48(p, y, x, 0x28FFFFFF);
        func_003B7798(a1, (s32)p);
    }
    c = func_0015DA88();
    b.b = *c;
    func_0015DAE0(&b, -14);
    if (chk(D_006354EF)) {
        func_0015DAD8(&b, 8, 8);
        func_0015DAD0(&b, -1);
        func_0015BDC8(a0);
    } else {
        func_0015BF64(a0);
    }
    if (chk(D_006354F0)) {
        func_0015DAD8(&b, 0x100, 8);
        func_0015DAD0(&b, -1);
        func_0015BDC8(a0 + 1);
    } else {
        func_0015BF64(a0 + 1);
    }
    if (chk(D_006354F2)) {
        func_0015DAD8(&b, 8, 0x140);
        func_0015DAD0(&b, -1);
        func_0015BDC8(a0 + 2);
    } else {
        func_0015BF64(a0 + 2);
    }
}

void func_0015BD28(s32 *p) {
    p[0] = 0;
    p[1] = 0;
    p[3] = 0;
}
