#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

struct Obj10 {
    unsigned char raw[0x10];
};

extern "C" {
extern char D_006E0AB8[];
extern char D_006E34A8[];
extern char D_006E34B0[];
void func_00255F4C(void *, s32) throw();
void func_00255F64(Obj10 *) throw();
Name func_00255F6C(Obj10 *, const char *, Name) throw();
f32 func_00256070(Obj10 *, const char *, f32) throw();
void func_0025614C(Obj10 *, const char *, s32) throw();
}

extern "C" s32 script_BindTester(s32 arg0, s32 arg1)
{
    Obj10 o;
    func_00255F4C(&o, arg1);
    func_00255F6C(&o, D_006E0AB8, Name());
    func_00256070(&o, D_006E34A8, 0.0f);
    func_0025614C(&o, D_006E34B0, 0);
    func_00255F64(&o);
    return 0;
}
