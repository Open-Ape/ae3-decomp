#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003BE148(f32);                         /* extern */
M2C_UNK func_003BE160(s32, s32, f32);               /* extern */
M2C_UNK func_003BE178(s32, s32, f32);               /* extern */
extern s32 (*D_0072C610)(void *, s32, s32, s32);
extern M2C_UNK (*D_00746E40)();

void func_003BE230(s32 arg0, s32 arg1, void *arg2) {
    func_003BE148(M2C_FIELD(arg2, f32 *, 0));
    func_003BE160(arg0, arg0, M2C_FIELD(arg2, f32 *, 4));
    func_003BE178(arg0, arg0, M2C_FIELD(arg2, f32 *, 8));
}
