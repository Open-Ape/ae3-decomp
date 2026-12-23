#include "common.h"
#include "m2c_macros.h"

void Entity_construct_base();
extern M2C_UNK MGSGenBombEntity_vtable;
extern M2C_UNK D_006FA1E0;

void MGSGenBombEntity_construct(void *arg0, s32 arg1, s128 arg2, s128 arg3, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
    Entity_construct_base(arg0, &D_006FA1E0, 0xA0, arg1, 4);
    M2C_FIELD(arg0, s128 *, 0x60) = arg2;
    M2C_FIELD(arg0, s128 *, 0x70) = arg3;
    M2C_FIELD(arg0, f32 *, 0x80) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x84) = fparg1;
    M2C_FIELD(arg0, f32 *, 0x88) = fparg2;
    M2C_FIELD(arg0, f32 *, 0x8C) = fparg3;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &MGSGenBombEntity_vtable;
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
}
