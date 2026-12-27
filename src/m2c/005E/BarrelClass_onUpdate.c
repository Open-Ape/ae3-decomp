#include "common.h"
#include "m2c_macros.h"

f32 Timer_get(f32 *);
void Timer_advance(f32 *, f32);
void BarrelClass_spawnBarrel(void *);

void BarrelClass_onUpdate(void *self) {
    f32 *timer = (f32 *)((u8 *)self + 0x48);
    f32 elapsed;

    M2C_FIELD(self, s32 *, 0x40)++;
    Timer_advance(timer, 1.0f);
    elapsed = Timer_get(timer);
    if (M2C_FIELD(M2C_FIELD(self, void **, 0x14), f32 *, 0x1A8) < elapsed) {
        BarrelClass_spawnBarrel(self);
        *timer = 0.0f;
    }
}
