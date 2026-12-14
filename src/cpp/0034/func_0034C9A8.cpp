// func_0034C9A8 and func_0034CA58: constructor (base-object and complete-object copies) of the "Getyou" state object
// (vtable D_006B3A68). (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

struct GetyouOwner {
    u8 pad000[0x840];
    s32 f840;
};

struct B_0034C9A8;
typedef void (B_0034C9A8::*Handler)();

extern "C" {
extern char D_006B3A68[];
extern char D_006B3AB8[];
extern const u128 D_00712B30; // "Getyou"
extern const Handler D_00712B40;
extern void func_005B0AB4(char *p);
extern void func_0032143C(void *, s32);
extern void func_0034CF08(B_0034C9A8 *, s32);
}

struct Timer {
    void *vtbl;
    u8 pad04[8];
    B_0034C9A8 *owner;
};

struct B_0034C9A8 {
    void *vtbl;
    u8 pad004[0xC];
    u128 name;
    GetyouOwner *owner;
    s32 f24;
    bool f28;
    bool f29;
    bool f2A;
    u8 pad2B[5];
    char f30[0x110];
    Handler handler;
    s32 f148;
    s32 f14C;
    bool f150;
    u8 pad151[0x2C];
    bool f17D;
    u8 pad17E[6];
    Timer timer;
    B_0034C9A8(GetyouOwner *o);
};

B_0034C9A8::B_0034C9A8(GetyouOwner *o)
{
    name = D_00712B30;
    owner = o;
    f24 = 0;
    f28 = false;
    f29 = false;
    f2A = false;
    vtbl = D_006B3A68;
    func_005B0AB4(f30);
    f14C = 0;
    f150 = false;
    handler = D_00712B40;
    f17D = false;
    func_0032143C(&timer, 0x12C);
    timer.vtbl = D_006B3AB8;
    timer.owner = this;
    f148 = o->f840;
    func_0034CF08(this, 0);
}
