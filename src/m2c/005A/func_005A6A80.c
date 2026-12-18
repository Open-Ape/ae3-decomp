#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a,b; } State;
extern const State D_00710130, D_00710138;
s32 func_00325E2C(void *);
void *func_00326030(s32);
s32 func_003439A0(void *, s32);
void func_00345570(void *, f32);
s32 func_00351218(void *);
s32 func_005A6F00(void *);

s32 func_005A6A80(void *self) {
    void *owner = M2C_FIELD(self, void **, 0x20);
    /* matching device: carry the status in t7 through the branch. */
    register s32 result asm("t7");
    func_00345570(owner, 0.0f);
    s32 status = func_005A6F00(self);
    result = status;
    if (status) return result;
    else {
        if (func_003439A0(owner, 2)) {
            M2C_FIELD(self, State *, 0x2C) = D_00710130;
            return func_00351218(self);
        }
        if (M2C_FIELD(owner, s32 *, 0x458) >= 12) {
            M2C_FIELD(self, State *, 0x2C) = D_00710138;
            return func_00351218(self);
        }
        void *target = M2C_FIELD(self, void **, 0x20);
        result = func_00325E2C(target) ? (s32)func_00326030((s32)target) : 0;
    }
    return result;
}
