/* matching device: limit the memory scheduling window to eight for the parameter block. */
#include "common.h"
#include "m2c_macros.h"

/* Inferred from the 48-byte argument block passed to func_00336254. */
typedef struct {
    s128 origin, position;
    s32 count;
    f32 distance, angle, speed;
} Params;
s32 func_00336254(s32, s32, s32, s32, s32, s32, s32);
void func_00351324(s32 *, s32);
int func_00350970(void);
void func_003466E4(void *, s32, s32);
extern f32 D_00635484;
void func_0059C0E4(void *self)
{
    void *actor = M2C_FIELD(self, void **, 0x20);
    M2C_FIELD(actor, s32 *, 0x8B8) = 0;
    if (!func_00350970())
        func_003466E4(actor, 0, 1);
    M2C_FIELD(actor, f32 *, 0x83C) = 9999.0f;
    s128 position = M2C_FIELD(actor, s128 *, 0xE0);
    f32 distance = (M2C_FIELD(actor, s32 *, 0x470) & 0x80) ? 30.0f : 22.0f;
    Params params;
    s32 slot = M2C_FIELD(self, s32 *, 0x118);

    s32 duration = (s32)(D_00635484 * 10.499998f * 0.016666666f);
    params.origin = 0;
    params.position = position;
    params.count = 8;
    params.distance = distance;
    params.angle = 0.8726645f;
    params.speed = 15.0f;
    s32 task = func_00336254((s32)actor, (s32)&params, 1, 12, duration, slot, 4);
    func_00351324(self, task);
}
