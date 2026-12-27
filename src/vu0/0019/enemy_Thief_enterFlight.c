/* matching device: -mvu0-use-vf1-vf31 keeps the scaled vector in the VU. */
#include "common.h"
#include "m2c_ee_packed.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));

void enemy_Move_begin(void *, f32, f32, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
s32 enemyEffect_playWithMatrix(void *, s128 *, s32, s32);
m2c_ee_v4si thief_findGround(Vec *);
s32 thief_playSound(void *, s128, f32);
s32 Puppet_getMatrix(void *);

extern M2C_UNK enemy_Thief_FlightTimerContinuation_vtable;
extern M2C_UNK enemy_Thief_FlightMoveContinuation_vtable;
extern const s128 D_006D1A10[2];
extern const s128 D_006D1A30[2];
extern M2C_UNK D_00732D80;
extern s8 D_00732F10;
extern s8 D_00732F18;
extern M2C_UNK *D_00732F20;
extern M2C_UNK *D_00732F28;

/* Field offsets follow the movement setup and the two 32-byte name copies. */
s32 enemy_Thief_enterFlight(u8 *self)
{
    s128 name[2];
    Vec probe;
    void *param;

    if (D_00732F10 == 0) {
        D_00732F20 = &enemy_Thief_FlightMoveContinuation_vtable;
        D_00732F10 = 1;
    }
    if (D_00732F18 == 0) {
        D_00732F28 = &enemy_Thief_FlightTimerContinuation_vtable;
        D_00732F18 = 1;
    }

    Vec *body = M2C_FIELD(self, Vec **, 0x2C);
    Vec scaled = __builtin_mips5900_vmulf(15, body[5], 20.0f, body[5]);
    probe = __builtin_mips5900_vadd(15, body[4], scaled, body[4]);
    M2C_FIELD(self, m2c_ee_v4si *, 0x700) = thief_findGround(&probe);
    param = M2C_FIELD(self, void **, 0x28);
    f32 turn = M2C_FIELD(param, f32 *, 0x208) * 0.01745329052f;
    f32 speed = M2C_FIELD(param, f32 *, 0x200) + M2C_FIELD(param, f32 *, 0x200);
    M2C_FIELD(self, _Bool *, 0x489) = 1;
    M2C_FIELD(self, s32 *, 0x47C) = 2;
    enemy_Move_begin(self + 0x420, speed, M2C_FIELD(param, f32 *, 0x1F8), turn);
    M2C_FIELD(self, s8 *, 0x488) = 0;
    M2C_FIELD(self, M2C_UNK ***, 0x498) = &D_00732F20;
    enemy_ActionMachine_dispatch(self + 0x4A4, 3);
    M2C_FIELD(self, s32 *, 0x5BC) = 0;
    M2C_FIELD(self, s8 *, 0x5C0) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x5B4) = &D_00732D80;
    M2C_FIELD(self, s8 *, 0x5C2) = 0;
    M2C_FIELD(self, s32 *, 0x5CC) = 0;
    enemy_ActionMachine_dispatch(self + 0x5D8, 3);
    M2C_FIELD(self, f32 *, 0x694) = 4.0f;
    M2C_FIELD(self, f32 *, 0x690) = 4.0f;
    M2C_FIELD(self, s32 *, 0x698) = 1;
    M2C_FIELD(self, M2C_UNK ***, 0x6A4) = &D_00732F28;
    enemy_ActionMachine_dispatch(self + 0x6A8, 3);

    s128 pos = M2C_FIELD(M2C_FIELD(self, void **, 0x2C), s128 *, 0x40);
    s128 lo = D_006D1A10[0];
    s128 hi = D_006D1A10[1];
    M2C_FIELD(self, s8 *, 0x3FC) = 0;
    name[0] = lo;
    name[1] = hi;
    thief_playSound(name, pos, 1.0f);
    name[0] = D_006D1A30[0];
    name[1] = D_006D1A30[1];
    enemyEffect_playWithMatrix(self + 0x904, name, Puppet_getMatrix(M2C_FIELD(self, void **, 0x2C)), 1);
    return 0;
}
