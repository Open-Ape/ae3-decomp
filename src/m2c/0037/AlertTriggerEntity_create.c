#include "common.h"
void *_Znwj(u32);
#include "m2c_macros.h"
void Entity_construct_base();
void TriggerBase_construct_base(void *, int, int, f32);
extern s32 AlertTriggerEntity_vtable;
extern s32 AlertTriggerPart_vtable;
extern s32 D_00715850;

void *AlertTriggerEntity_create(void *arg0) {
    void *temp_v0;

    temp_v0 = _Znwj(0xA0);
    Entity_construct_base(temp_v0, &D_00715850, 0xA0, arg0, 5);
    M2C_FIELD(temp_v0, s128 *, 0x60) = (s128) M2C_FIELD(arg0, s128 *, 0);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &AlertTriggerEntity_vtable;
    M2C_FIELD(temp_v0, s128 *, 0x70) = (s128) M2C_FIELD(arg0, s128 *, 0x10);
    TriggerBase_construct_base(temp_v0 + 0x80, 0, 9, 0.0f);
    M2C_FIELD(temp_v0, s8 *, 0x94) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0x80) = &AlertTriggerPart_vtable;
    return temp_v0;
}
