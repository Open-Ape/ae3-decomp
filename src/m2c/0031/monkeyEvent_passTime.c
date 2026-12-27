#include "common.h"
#include "m2c_macros.h"
extern f32 game_pictureTime;

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void monkeyEvent_passTime(void *arg0, s32 arg1, f32 fparg0) {
    f32 temp_f0;
    f32 temp_f3;
    f32 var_f1;
    void *temp_t7;

    temp_f3 = M2C_FIELD(arg0, f32 *, 0x10);
    if (!(temp_f3 < 0.0f)) {
        var_f1 = game_pictureTime;
        if (arg1 == 1) {
            var_f1 *= M2C_FIELD(M2C_FIELD(arg0, void **, 0), f32 *, 0x68);
        }
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x14);
        M2C_FIELD(arg0, s8 *, 0x18) = 0;
        if (temp_f0 > 0.0f) {
            M2C_FIELD(arg0, f32 *, 0x14) = EE_fmaxx((f32) (temp_f0 - var_f1), 0.0f);
            return;
        }
        temp_t7 = M2C_FIELD(arg0, void **, 0);
        if (M2C_FIELD(temp_t7, f32 *, 0x78) < fparg0) {
            if (fparg0 < M2C_FIELD(temp_t7, f32 *, 0x74)) {
                if (var_f1 < temp_f3) {
                    M2C_FIELD(arg0, f32 *, 0x10) = EE_fmaxx(temp_f3 - var_f1, 0.0f);
                } else {
                    M2C_FIELD(arg0, f32 *, 0x10) = 0.0f;
                    M2C_FIELD(arg0, s8 *, 0x18) = 1;
                }
            }
        }
    }
}
