/* The base constructor uses a 0x120-byte object. The byte at +0x118 holds the first-use flag. */
#include "common.h"
#include "m2c_macros.h"
#include "game/entity/GuideEntity.h"

void Entity_construct_base(void *, const void *, s32, const void *, s32);
_Bool guide_loadLayouts(void);
void *guide_createSign(s32);
void EntityTransform_construct();
void EntityTransform_constructFromName();
/* The C++ Name return slot is the first argument in the EE calling convention. */
void luaParam_getName(void *, const void *, const void *);
void luaParam_setNamespaceFromEntity(s32);
extern M2C_UNK GuideEntity_vtable;
extern M2C_UNK D_00718790;
extern M2C_UNK D_00718798;
extern M2C_UNK D_007187A8;

void GuideEntity_construct(GuideEntity *self, void *arg1) {
    u8 sp[0x90] __attribute__((aligned(16)));

    Entity_construct_base(self, &D_00718790, 0x120, arg1, 5);
    *(s128 *)&self->settings.name = (s128) M2C_FIELD(arg1, s128 *, 0);
    self->vtable = &GuideEntity_vtable;
    *(s128 *)((u8 *)&self->settings.name + 16) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    *(s128 *)&self->settings.place = (s128) M2C_FIELD(arg1, s128 *, 0x20);
    *(s128 *)((u8 *)&self->settings.place + 16) = (s128) M2C_FIELD(arg1, s128 *, 0x30);
    EntityTransform_construct(&self->transform.position);
    *(s32 *)&self->sign = 0;
    *(s32 *)&self->time = 0;
    self->f118 = guide_loadLayouts();
    M2C_FIELD(sp, s128 *, 0x70) = *(s128 *)&self->settings.place;
    M2C_FIELD(sp, s128 *, 0x80) = *(s128 *)((u8 *)&self->settings.place + 16);
    EntityTransform_constructFromName(sp, sp + 0x70, 1);
    self->transform.position = M2C_FIELD(sp, s128 *, 0x0);
    self->transform.rotation = M2C_FIELD(sp, s128 *, 0x10);
    self->transform.scale = M2C_FIELD(sp, s128 *, 0x20);
    self->transform.matrix[0] = M2C_FIELD(sp, s128 *, 0x30);
    self->transform.matrix[1] = M2C_FIELD(sp, s128 *, 0x40);
    self->transform.matrix[2] = M2C_FIELD(sp, s128 *, 0x50);
    self->transform.matrix[3] = M2C_FIELD(sp, s128 *, 0x60);
    luaParam_setNamespaceFromEntity((s32)self);
    luaParam_getName(sp + 0x70, &D_00718798, &D_007187A8);
    self->sign = guide_createSign((s32)(sp + 0x70));
}
