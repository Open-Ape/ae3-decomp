#include "common.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct Object { virtual void release(); virtual void destroy(); };
struct Owner { u8 pad[0x18]; Object *obj; };
extern "C" {
extern Name D_006E7590;
void func_0026F17C();
void func_00287460();
void func_001656BC();
void func_00267658();
void ***func_00281870();
void func_002819B0(s32 *, s32);
void func_00290680();

s32 func_004F14B0(Owner *self)
{
    if (self->obj)
        self->obj->destroy();
    func_0026F17C();
    func_00287460();
    func_001656BC();
    func_00267658();
    Name key(D_006E7590);
    func_002819B0((s32 *)func_00281870(), (s32)&key);
    func_00290680();
    return 1;
}
}
