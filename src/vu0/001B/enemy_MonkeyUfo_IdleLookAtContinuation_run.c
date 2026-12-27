/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for this instruction order. */
#include "common.h"
#include "m2c_macros.h"
typedef float Vec __attribute__((vector_size(16)));
void enemy_Move_begin(void *, f32, f32, f32);
int enemy_ActionMachine_dispatch(void *, int);
s32 sufo_pickByWeight(s32 *, s32);
s128 enemy_MonkeyUfo_getHoverPosition(void *, Vec *);
extern u8 enemy_MonkeyUfo_IdleMoveContinuation_vtable;
extern f32 D_006D51E0[];
extern s32 D_006D5210[];
extern s8 D_00735068;
extern u8 *D_00735158;

/* Only a2 is read. The two preceding argument types are unknown. */
void enemy_MonkeyUfo_IdleLookAtContinuation_run(u32 unused0, u32 unused1, u8 *self)
{
    Vec pos, axis, target;
    void *p;
    f32 scale;
    if (!D_00735068) {
        D_00735158 = &enemy_MonkeyUfo_IdleMoveContinuation_vtable;
        D_00735068 = 1;
    }
    scale = D_006D51E0[sufo_pickByWeight(D_006D5210, 4)];
    /* matching device: materialize the lane mask here to schedule the scale load before the multiply. */
    int lanes = 15;
    p = M2C_FIELD(self, void **, 0x34);
    axis = M2C_FIELD(p, Vec *, 0x50);
    pos = M2C_FIELD(p, Vec *, 0x40);
    axis = __builtin_mips5900_vmulf(lanes, axis, 100.0f, axis);
    axis = __builtin_mips5900_vmulf(15, axis, scale, axis);
    target = __builtin_mips5900_vadd(15, pos, axis, pos);
    M2C_FIELD(self, s128 *, 0x6E0) = enemy_MonkeyUfo_getHoverPosition(self + 0x10, &target);
    M2C_FIELD(self, s8 *, 0x459) = 1;
    M2C_FIELD(self, s32 *, 0x44C) = 2;
    enemy_Move_begin(self + 0x3F0, 100.0f, 0.0f, 10.0f);
    M2C_FIELD(self, f32 *, 0x454) = scale;
    M2C_FIELD(self, s8 *, 0x458) = 0;
    M2C_FIELD(self, u8 ***, 0x468) = &D_00735158;
    enemy_ActionMachine_dispatch(self + 0x474, 3);
}
