#include "common.h"
#include "m2c_macros.h"

void cameras_shake(f32, f32, f32, f32);
f32 luaParam_getNumber(M2C_UNK *, f32);
typedef struct { s128 a, b; } Name;
void luaParam_setNamespaceFromName(Name *);
extern M2C_UNK D_00717910;
extern M2C_UNK D_00717918;
extern M2C_UNK D_00717920;
extern M2C_UNK D_00717928;

/* Shakes the picture with the strength, frequency and time in seconds from the script parameters and ends at once. */
s32 OrderQuake_run(void *arg0) {
    f32 var_f21;
    f32 var_f22;
    f32 var_f23;

    Name name = M2C_FIELD(arg0, Name *, 0x50);
    luaParam_setNamespaceFromName(&name);
    var_f23 = luaParam_getNumber(&D_00717910, 0.0f);
    var_f22 = luaParam_getNumber(&D_00717918, 0.0f);
    var_f21 = luaParam_getNumber(&D_00717920, 0.0f);
    cameras_shake(var_f23, var_f22, var_f21, luaParam_getNumber(&D_00717928, 0.0f));
    return 1;
}
