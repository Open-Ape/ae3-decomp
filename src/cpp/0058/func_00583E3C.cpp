#include "common.h"

extern u8 D_006B1DE8[];

struct Arg {
    void *vt;
    s32 f4;
    s32 pad[2];
    u128 q;
    Arg(s32 x, const u128 &y) {
        vt = D_006B1DE8;
        f4 = x;
        q = y;
    }
};

struct Obj {
    u8 pad0[0x20];
    void *f20;
    u8 pad24[0x8];
    s32 f2C;
    u8 pad30[0x2C];
    s32 f5C;
    bool Tick() { return --f5C < 1; }
};

extern u8 *D_0069712C;
extern "C" s32 func_003439A0(void *, s32);
extern "C" s32 func_00583EC8(Obj *, s32, s32, s32, const Arg &);

extern "C" s32 func_00583E3C(Obj *p) {
    bool r = false;
    void *h = p->f20;
    bool hit = p->Tick();
    if (hit) {
        r = func_003439A0(h, 20) == 0;
    }
    return func_00583EC8(p, r, hit, 8, Arg(p->f2C, *(u128 *)(D_0069712C + 0x110)));
}
