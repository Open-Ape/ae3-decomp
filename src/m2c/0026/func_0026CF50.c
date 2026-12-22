#include "common.h"
#include "m2c_macros.h"

void func_0026CD6C(f32);
void func_0026CE64(f32);
extern M2C_UNK *D_006496F4;

void func_0026CF50(f32 arg0) {
    if (M2C_FIELD(D_006496F4, u8 *, 4) != 0) {
        func_0026CE64(arg0);
        return;
    }
    func_0026CD6C(arg0);
}
