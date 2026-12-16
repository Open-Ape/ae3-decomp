#include "common.h"
#include "m2c_macros.h"

void func_0020C0F8(f32, f32, f32, f32);
f32 func_0037B960(M2C_UNK *, f32);
typedef struct { s128 a, b; } Name;
void func_0037C27C(Name *);
extern M2C_UNK D_00717910;
extern M2C_UNK D_00717918;
extern M2C_UNK D_00717920;
extern M2C_UNK D_00717928;

s32 func_005D2FB0(void *arg0) {
    f32 var_f21;
    f32 var_f22;
    f32 var_f23;

    Name name = M2C_FIELD(arg0, Name *, 0x50);
    func_0037C27C(&name);
    var_f23 = func_0037B960(&D_00717910, 0.0f);
    var_f22 = func_0037B960(&D_00717918, 0.0f);
    var_f21 = func_0037B960(&D_00717920, 0.0f);
    func_0020C0F8(var_f23, var_f22, var_f21, func_0037B960(&D_00717928, 0.0f));
    return 1;
}
