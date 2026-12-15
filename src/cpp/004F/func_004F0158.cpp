#include "common.h"

struct Name { u128 a, b; };

struct Obj_004F0158 {
    u8 pad0[0x30];
    bool active;
    u8 pad31[0x1F];
    u8 m50[0x10];
};

extern "C" {
extern Name D_006E6EF0;
void func_0027A520(void *);
void func_00203660();
void func_0026CB8C();
void func_00267658();
void *func_00281870();
void func_002819B0(void *, Name *);
void func_0015A75C(void *);
void func_0020B86C();
void func_0026CCC0();
void func_00287460();
}

extern "C" s32 func_004F0158(Obj_004F0158 *self)
{
    func_0027A520(self);
    func_00203660();
    func_0026CB8C();
    if (self->active) {
        func_00267658();
    }
    Name n = D_006E6EF0;
    func_002819B0(func_00281870(), &n);
    func_0015A75C(self->m50);
    func_0020B86C();
    func_0026CCC0();
    func_00287460();
    return 2;
}
