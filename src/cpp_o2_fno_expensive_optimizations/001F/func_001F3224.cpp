/* matching device: -fno-expensive-optimizations preserves the instruction order and register allocation. */
#include "common.h"

struct Step;
struct Base_001F3224 {
    u8 pad0[0x238];
};
struct A_001F3224 {
    u8 pad0[0x758 - 0x23C];
};
struct B_001F3224 {
    u8 pad0[0x1C];
};
struct C_001F3224 {
    u8 pad0[0x7F4 - 0x7D8];
};

extern "C" {
void func_0025B550(Base_001F3224 *);
void func_0028E6A4(A_001F3224 *);
void func_00256CD0(B_001F3224 *);
void func_001F792C(C_001F3224 *);
extern void *D_006AD8A8;
}

struct Obj_001F3224 : Base_001F3224 {
    s32 f238;
    A_001F3224 f23C;
    void Fortune12Signs(Step *) __asm__("func_001F36F4");
};
typedef void (Obj_001F3224::*Handler)(Step *);
extern "C" void *func_004D0F84(void *, const char *, Handler, s32);

struct Full_001F3224 {
    void *vt;
    u8 pad4[0x238 - 0x4];
    s32 f238;
    A_001F3224 f23C;
    B_001F3224 f758;
    u8 pad774[0x7D8 - 0x774];
    C_001F3224 f7D8;
    B_001F3224 f7F4;
    B_001F3224 f810[2];
    u8 pad848[0x8A0 - 0x848];
    s32 f8A0;
    s32 f8A4;
    s32 f8A8;
};

extern "C" void func_001F3224(Full_001F3224 *self)
{
    B_001F3224 *p = self->f810;
    func_0025B550((Base_001F3224 *)self);
    self->f238 = 0;
    self->vt = &D_006AD8A8;
    func_0028E6A4(&self->f23C);
    func_00256CD0(&self->f758);
    func_001F792C(&self->f7D8);
    func_00256CD0(&self->f7F4);
    {
        s32 i = 1;
    loop:
        func_00256CD0(p);
        i--;
        p++;
        if (i != -1)
            goto loop;
    }
    self->f8A0 = 0;
    self->f8A4 = 0;
    self->f8A8 = 0;
    func_004D0F84(self, "Fortune12Signs", &Obj_001F3224::Fortune12Signs, 0x10);
}
