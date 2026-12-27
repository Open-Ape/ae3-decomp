#include "common.h"
#include "m2c_macros.h"

f32 fastCos(f32);
void Timer_set(void *, f32);
f32 Timer_get();
void Timer_wrap(void *, f32);
void Timer_advance(void *, f32);
void PathMotion_moveToTime(s32, f32);
f32 PathMotion_getLength();

void CosPathBehavior_onUpdate(void *arg0) {
    u8 sp[0x10] __attribute__((aligned(16)));
    void *temp_s1;
    void *temp_s2;

    temp_s1 = arg0 + 0x40;
    temp_s2 = arg0 + 0x44;
    Timer_advance(temp_s1, 1.0f);
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (fastCos(Timer_get(temp_s1) * 0.125f) * 0.03f);
    Timer_set((sp + 0x0), Timer_get(temp_s2) + M2C_FIELD(arg0, f32 *, 0x48));
    M2C_FIELD(arg0, f32 *, 0x44) = M2C_FIELD(sp, f32 *, 0x0);
    Timer_wrap(temp_s2, PathMotion_getLength(M2C_FIELD(arg0, s32 *, 0x14)));
    PathMotion_moveToTime(M2C_FIELD(arg0, s32 *, 0x14), M2C_FIELD(arg0, f32 *, 0x44));
}
