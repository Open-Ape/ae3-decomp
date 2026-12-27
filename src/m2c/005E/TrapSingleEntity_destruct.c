#include "common.h"
#include "game/entity/TrapSingleEntity.h"
s32 luaParams_clear();
s32 FogParamHolder_destruct();
s32 LightHolder_destruct();
s32 SpringHolder_destruct();
void trapSingle_forget();
void MessagePipe_destruct();
void snapPlayer_deleteCounters();
void trapConfig_destroy();
s32 vector_deleteEach_BreakableSettings();
void vector_free_BreakableSettings();
void vector_free_Entity();
void *memmove(void *, const void *, unsigned);
extern s32 Entity_vtable;
extern s32 TrapSingleEntity_vtable;

void TrapSingleEntity_destruct(TrapSingleEntity *self)
{
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_t7;
    s32 temp_t7_2;

    self->vtable = &TrapSingleEntity_vtable;
    luaParams_clear();
    vector_deleteEach_BreakableSettings(self->f84, self->f88, 0);
    temp_s2 = self->f90;
    temp_s0 = self->f94;
    memmove((void *)temp_s2, (void *)temp_s0, 0);
    self->f94 = (s32)(self->f94 - (((s32)(temp_s0 - temp_s2) >> 2) * 4));
    trapSingle_forget();
    snapPlayer_deleteCounters();
    trapConfig_destroy();
    MessagePipe_destruct(&self->messages[0]);
    temp_t7 = self->f90;
    vector_free_Entity(temp_t7, (s32)(self->f98 - temp_t7) >> 2);
    temp_t7_2 = self->f84;
    vector_free_BreakableSettings(temp_t7_2, (s32)(self->f8C - temp_t7_2) >> 2);
    SpringHolder_destruct(&self->spring[0]);
    LightHolder_destruct(&self->lightHolder[0]);
    FogParamHolder_destruct(&self->fogParamHolder[0]);
    self->vtable = &Entity_vtable;
}
