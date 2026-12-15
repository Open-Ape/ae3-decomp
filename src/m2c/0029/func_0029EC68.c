#include "common.h"

#include "m2c_macros.h"
void func_0028419C();
M2C_UNK func_002A2FD8();
M2C_UNK func_002A36FC();
f32 func_002A3AE4();
M2C_UNK func_002A5CD0();
M2C_UNK func_002A73B4();
void func_0038BE60();
M2C_UNK func_00536D48();
typedef struct { int id; u8 active; } State;
extern State D_006925C8;
extern s32 D_006925D0;
extern s32 D_006925E4;
extern s32 D_0069260C;
extern M2C_UNK D_006F32B0;
extern s32 D_0073FE74;
extern M2C_UNK func_0029E868;

void func_0029EC68(void) {
    State *state = &D_006925C8;
    if (state->active == 0) {
        func_00536D48(D_006925E4, &D_006F32B0);
        func_002A2FD8(D_0069260C);
        func_002A36FC(D_0069260C, 0);
        D_0073FE74 = 0;
        D_006925D0 = 0;
        state->active = 1U;
    }
    func_0028419C();
    func_002A5CD0(D_0069260C);
    func_002A73B4(D_0069260C);
    if (func_002A3AE4(D_0069260C, 0) >= 1.0f) {
        func_0038BE60(state, &func_0029E868);
    }
}
