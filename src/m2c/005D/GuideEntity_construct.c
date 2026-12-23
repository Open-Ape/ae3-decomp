/* The base constructor uses a 0x120-byte object. The byte at +0x118 holds the first-use flag. */
#include "common.h"
#include "m2c_macros.h"

void Entity_construct_base(void *, const void *, s32, const void *, s32);
_Bool func_0037745C(void);
void *func_003776D0(s32);
void func_00379864();
void func_00379B9C();
/* The C++ Name return slot is the first argument in the EE calling convention. */
void func_0037BDC8(void *, const void *, const void *);
void func_0037C384(s32);
extern M2C_UNK GuideEntity_vtable;
extern M2C_UNK D_00718790;
extern M2C_UNK D_00718798;
extern M2C_UNK D_007187A8;

void GuideEntity_construct(void *arg0, void *arg1) {
    u8 sp[0x90] __attribute__((aligned(16)));

    Entity_construct_base(arg0, &D_00718790, 0x120, arg1, 5);
    M2C_FIELD(arg0, s128 *, 0x60) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &GuideEntity_vtable;
    M2C_FIELD(arg0, s128 *, 0x70) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x80) = (s128) M2C_FIELD(arg1, s128 *, 0x20);
    M2C_FIELD(arg0, s128 *, 0x90) = (s128) M2C_FIELD(arg1, s128 *, 0x30);
    func_00379864(arg0 + 0xA0);
    M2C_FIELD(arg0, s32 *, 0x110) = 0;
    M2C_FIELD(arg0, s32 *, 0x114) = 0;
    M2C_FIELD(arg0, _Bool *, 0x118) = func_0037745C();
    M2C_FIELD(sp, s128 *, 0x70) = M2C_FIELD(arg0, s128 *, 0x80);
    M2C_FIELD(sp, s128 *, 0x80) = M2C_FIELD(arg0, s128 *, 0x90);
    func_00379B9C(sp, sp + 0x70, 1);
    M2C_FIELD(arg0, s128 *, 0xA0) = M2C_FIELD(sp, s128 *, 0x0);
    M2C_FIELD(arg0, s128 *, 0xB0) = M2C_FIELD(sp, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0xC0) = M2C_FIELD(sp, s128 *, 0x20);
    M2C_FIELD(arg0, s128 *, 0xD0) = M2C_FIELD(sp, s128 *, 0x30);
    M2C_FIELD(arg0, s128 *, 0xE0) = M2C_FIELD(sp, s128 *, 0x40);
    M2C_FIELD(arg0, s128 *, 0xF0) = M2C_FIELD(sp, s128 *, 0x50);
    M2C_FIELD(arg0, s128 *, 0x100) = M2C_FIELD(sp, s128 *, 0x60);
    func_0037C384((s32)arg0);
    func_0037BDC8(sp + 0x70, &D_00718798, &D_007187A8);
    M2C_FIELD(arg0, void **, 0x110) = func_003776D0((s32)(sp + 0x70));
}
