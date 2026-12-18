#include "common.h"
#include "m2c_macros.h"
typedef struct { s128 a, b; } Name;
void func_002767F4(void *);
s32 func_00276B68(void *, const Name *, s32, s32, f32);
f32 func_002773D4(void *, s32, s32);
extern const f32 D_00635488;
extern Name D_006FBEE0;

s32 func_002CCE34(void *self)
{
    Name name;
    f32 duration;
    f32 elapsed;
    s32 finished;
    void *target;

    if (M2C_FIELD(self, f32 *, 0x2B4) == 0.0f) {
        target = M2C_FIELD(self, void **, 0x298);
        name = D_006FBEE0;
        if (func_00276B68(target, &name, 0, 0, 0.0f) != 0) {
            func_002767F4(target);
        }
        duration = func_002773D4(target, 0, 0);
        M2C_FIELD(self, f32 *, 0x2B8) = duration;
        /* matching device: keep the duration store before reloading the target. */
        __asm__("" : "+r"(self));
        M2C_FIELD(M2C_FIELD(self, void **, 0x298), _Bool *, 0xF0) = 0;
        M2C_FIELD(self, f32 *, 0x2B8) = (f32) (duration - D_00635488);
    }
    finished = 1;
    elapsed = M2C_FIELD(self, f32 *, 0x2B4) + D_00635488;
    M2C_FIELD(self, f32 *, 0x2B4) = elapsed;
    if (!(M2C_FIELD(self, f32 *, 0x2B8) <= elapsed)) {
        finished = 0;
    }
    return finished;
}
