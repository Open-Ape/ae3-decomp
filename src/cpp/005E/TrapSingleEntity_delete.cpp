// TrapSingleEntity_delete: deleting destructor of the class whose vtable is at 0x006B57E0 (the non-deleting copy is
// TrapSingleEntity_destruct).
#include "game/entity/TrapSingleEntity.h"

extern "C" {
void luaParams_clear() throw();
void vector_deleteEach_BreakableSettings(s32, s32, s32) throw();
void trapSingle_forget() throw();
void snapPlayer_deleteCounters() throw();
void trapConfig_destroy() throw();
void MessagePipe_destruct(void *) throw();
void vector_free_Entity(s32, s32) throw();
void vector_free_BreakableSettings(s32, s32) throw();
void SpringHolder_destruct(void *) throw();
void LightHolder_destruct(void *) throw();
void FogParamHolder_destruct(void *) throw();
void *memmove(void *, const void *, unsigned int) throw();
}

TrapSingleEntity::~TrapSingleEntity() throw()
{
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_t7;
    s32 temp_t7_2;

    luaParams_clear();
    vector_deleteEach_BreakableSettings(f84, f88, 0);
    temp_s2 = f90;
    temp_s0 = f94;
    memmove((void *)temp_s2, (void *)temp_s0, 0);
    f94 = (s32)(f94 - (((s32)(temp_s0 - temp_s2) >> 2) * 4));
    trapSingle_forget();
    snapPlayer_deleteCounters();
    trapConfig_destroy();
    MessagePipe_destruct(messages);
    temp_t7 = f90;
    vector_free_Entity(temp_t7, (s32)(f98 - temp_t7) >> 2);
    temp_t7_2 = f84;
    vector_free_BreakableSettings(temp_t7_2, (s32)(f8C - temp_t7_2) >> 2);
    SpringHolder_destruct(spring);
    LightHolder_destruct(lightHolder);
    FogParamHolder_destruct(fogParamHolder);
}
