#include "common.h"
#include "m2c_macros.h"

M2C_UNK Timer_advance(void *, f32);
M2C_UNK func_00616BC0(void *);
extern f32 D_00635488;

void TieEntity_update(void *arg0) {
    Timer_advance(arg0 + 0x1A0, 1.0f);
    M2C_FIELD(arg0, f32 *, 0x2F0) = (f32) (M2C_FIELD(arg0, f32 *, 0x2F0) + D_00635488);
    Timer_advance(arg0 + 0x1B0, 1.0f);
    func_00616BC0(arg0);
}
