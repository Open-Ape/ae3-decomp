#include "common.h"
#include "m2c_macros.h"

void *_Znwj(M2C_UNK);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void EntityState_construct_base();
void func_003781D0();
s32 func_0037AB94();
Name func_0037BDC8(const char *, const char *);
void func_0037C0D8();
extern f32 D_00635488;
extern M2C_UNK GIdle_vtable;
extern M2C_UNK D_00718B08;
extern M2C_UNK D_00718BC0;
extern M2C_UNK D_00718BC8;
extern M2C_UNK D_00718BD8;

void GDownChop_onUpdate(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    Name *var_s1;
    f32 temp_f0;
    void *var_s0;
    void *var_s2;

    var_s2 = arg0;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x40) + D_00635488;
    M2C_FIELD(arg0, f32 *, 0x40) = temp_f0;
    if (temp_f0 > 1.0f) {
        func_0037C0D8(&D_00718B08);
        *(Name *)sp = func_0037BDC8((const char *)&D_00718BC8, (const char *)&D_00718BC0);
        if (func_0037AB94(sp) == 0) {
            var_s1 = (Name *)(sp + 0x20);
            var_s0 = _Znwj(0x50);
            *var_s1 = Octaword_fromText((const char *)&D_00718BD8);
            EntityState_construct_base(var_s0, var_s1);
            M2C_FIELD(var_s0, s32 *, 0x40) = 0;
            M2C_FIELD(var_s0, M2C_UNK **, 0) = &GIdle_vtable;
            func_003781D0(var_s2, var_s0);
        }
    }
}
