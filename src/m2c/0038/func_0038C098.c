#include "common.h"
#include "m2c_macros.h"

void func_0038D9CC(void *, s32);
M2C_UNK func_0038EFC8(void *, f32);                 /* extern */

void func_0038C098(void *arg0) {
    func_0038D9CC(M2C_FIELD(arg0, void **, 0), 8);
    func_0038EFC8(M2C_FIELD(arg0, void **, 0), (f32) (s32) M2C_FIELD(arg0, f32 *, 8));
}
