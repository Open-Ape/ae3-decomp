#include "common.h"

extern "C" void func_00243FB8(void *, s32) throw();
extern "C" void func_0036F150(void *, s32, s32, s32) throw();

struct Scope_00238A00 {
    Scope_00238A00() {}
    Scope_00238A00(const Scope_00238A00 &) {}
    ~Scope_00238A00() {}
};

struct Pool_00238A00 {
    u8 b[0x10];
    Pool_00238A00(s32 a, s32 b, s32 c, const Scope_00238A00 & = Scope_00238A00()) { func_0036F150(this, a, b, c); }
};
struct Mgr_00238A00 {
    s32 m0;
    Pool_00238A00 *p4;
    s32 m8;
    s32 mC;
    s32 m10;
    u8 b14;
};

extern "C" void *_Znwj(u32);
extern Mgr_00238A00 *D_006490C0;

extern "C" void func_00238A00(void)
{
    Mgr_00238A00 *o = (Mgr_00238A00 *)_Znwj(0x18);
    Pool_00238A00 *p;
    func_00243FB8(o, 0x30);
    o->m8 = 0;
    o->mC = 0;
    o->m10 = 0;
    o->b14 = 0;
    p = new Pool_00238A00(8, 0x10, 0);
    o->p4 = p;
    D_006490C0 = o;
}
