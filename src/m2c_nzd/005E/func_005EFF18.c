/* matching device: -mno-check-zero-division omits the divide trap on the period. */
#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
extern f32 D_00635488;
extern const s32 D_006999C8, D_006999CC, D_006999D0;
extern f32 D_006999D4;
extern const Name D_0071A490;

void func_005EFF18(void *self)
{
    if (!M2C_FIELD(self, u8 *, 0x510)) {
        if (M2C_FIELD(self, u8 *, 0x511)) {
            s32 count = M2C_FIELD(self, s32 *, 0x514) + 1;
            s32 pos = count % D_006999C8;
            M2C_FIELD(self, s32 *, 0x514) = count;
            if (pos == D_006999CC || pos == D_006999D0) {
                Name key;
                s128 lo = D_0071A490.a;
                s128 hi = D_0071A490.b;
                M2C_FIELD(self, f32 *, 0x520) = D_00635488 * D_006999D4;
                /* matching device: store the timer before either half of the key. */
                __asm__("" : "+r"(lo), "+r"(hi) : "m"(M2C_FIELD(self, f32 *, 0x520)));
                key.a = lo;
                key.b = hi;
                func_0036252C(&key, M2C_FIELD(self, s128 *, 0x30), 64, 64, 0, 0, 0, 1.0f);
            }
            M2C_FIELD(self, u8 *, 0x511) = 0;
        } else {
            M2C_FIELD(self, s32 *, 0x514) = 0;
            M2C_FIELD(self, f32 *, 0x520) = 0.0f;
        }
    }
}
