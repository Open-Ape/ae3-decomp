#include "common.h"
#include "m2c_macros.h"

f32 func_0037A6E4(f32 *);
void func_0037A738(f32 *, f32);
void func_005EDE58(void *);

void func_005EDCE0(void *self) {
    f32 *timer = (f32 *)((u8 *)self + 0x48);
    f32 elapsed;

    M2C_FIELD(self, s32 *, 0x40)++;
    func_0037A738(timer, 1.0f);
    elapsed = func_0037A6E4(timer);
    if (M2C_FIELD(M2C_FIELD(self, void **, 0x14), f32 *, 0x1A8) < elapsed) {
        func_005EDE58(self);
        *timer = 0.0f;
    }
}
