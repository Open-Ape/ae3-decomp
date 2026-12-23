#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void func_00221650();
void func_00350874();
void func_00381724();
void func_00381950();
void func_00382670();
extern M2C_UNK Entity_vtable;
extern void *PlayerEntity_vtable[];
extern M2C_UNK D_006B3970;
extern s128 D_00712240;
extern s128 D_00712250;

void PlayerEntity_delete(void *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;
    void **temp_t7;

    /* matching device: reuse the installed table for the first callback. */
    register void **vt asm("t6") = PlayerEntity_vtable;
    M2C_FIELD(arg0, void **, 0) = vt;
    __asm__("" : "+r"(vt));
    temp_v0 = M2C_FIELD(vt, s32 (**)(void *, s128), 8)(arg0, D_00712240);
    if (temp_v0 != 0) {
        func_00381950(temp_v0);
    }
    temp_v0_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 (**)(void *, s128), 8)(arg0, D_00712250);
    if (temp_v0_2 != 0) {
        func_00381950(temp_v0_2);
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x58);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    func_00350874();
    func_00221650(0);
    func_00382670(arg0 + 0x1A0);
    M2C_FIELD(arg0, M2C_UNK **, 0x188) = &D_006B3970;
    func_00381724(arg0 + 0x188);
    M2C_FIELD(arg0, void **, 0) = &Entity_vtable;
    _ZdlPv(arg0);
}
