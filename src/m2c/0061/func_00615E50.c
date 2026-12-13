#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0037A738(void *, f32);                 /* extern */
M2C_UNK func_00616BC0(void *);                      /* extern */
extern f32 D_00635488;

void func_00615E50(void *arg0) {
    func_0037A738(arg0 + 0x1A0, 1.0f);
    M2C_FIELD(arg0, f32 *, 0x2F0) = (f32) (M2C_FIELD(arg0, f32 *, 0x2F0) + D_00635488);
    func_0037A738(arg0 + 0x1B0, 1.0f);
    func_00616BC0(arg0);
}
