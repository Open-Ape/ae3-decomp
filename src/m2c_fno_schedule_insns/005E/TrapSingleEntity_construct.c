/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"
#include "game/entity/TrapSingleEntity.h"

void Entity_construct_base();
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void Timer_set(void *, f32);
void ArgBreak_construct();
void DashBallHolder_construct();
void FogParamHolder_construct();
void LightHolder_construct();
void SpringHolder_construct();
void MessagePipe_construct();
void snapPlayer_createCounters();
void trapConfig_create();
extern M2C_UNK TrapSingleEntity_vtable;
extern M2C_UNK D_007194E8;
extern M2C_UNK D_007194F0;

void TrapSingleEntity_construct(TrapSingleEntity *self) {
    u8 sp[0x40] __attribute__((aligned(16)));
    s32 var_t6;

    *(Name *)sp = Octaword_fromText((const char *)&D_007194E8);
    Entity_construct_base(self, &D_007194F0, 0x8B0, sp, 1);
    self->vtable = &TrapSingleEntity_vtable;
    Timer_set(&self->clock, 0.0f);
    self->time = 0.0f;
    ArgBreak_construct(&self->argBreak, self);
    DashBallHolder_construct(&self->dashBallHolder, self);
    FogParamHolder_construct(&self->fogParamHolder[0], self);
    LightHolder_construct(&self->lightHolder[0], self);
    SpringHolder_construct(&self->spring[0], self);
    self->f84 = 0;
    self->f88 = 0;
    self->f8C = 0;
    self->f90 = 0;
    self->f94 = 0;
    self->f98 = 0;
    var_t6 = 0x7F;
    do {
        var_t6 -= 1;
    } while (var_t6 != -1);
    MessagePipe_construct(&self->messages[0]);
    trapConfig_create();
    self->frames = 0;
    self->f8A0 = 0;
    snapPlayer_createCounters();
}
