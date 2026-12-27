/* matching device: -fno-strict-aliasing keeps the row copies and pointer stores in order. */
#include "common.h"
#include "m2c_macros.h"
#include "game/entity/TexScrollEntity.h"

void Entity_construct_base(void *, const void *, s32, const void *, s32);
void *Scene_findModel(void *, const void *);
void ***getSceneManager(void);
s32 SceneManager_getFirst(void ****);
extern void *TexScrollEntity_vtable[];
extern char D_00717D70[];

void TexScrollEntity_construct(TexScrollEntity *self, void *source)
{
    void *name;
    void **vt;
    s128 first, second;

    Entity_construct_base(self, D_00717D70, 0xF0, source + 0x20, 5);
    name = source + 0x40;
    first = M2C_FIELD(source, s128 *, 0x40);
    self->offset = 0;
    /* matching device: finish the quadword clear before copying the first row. */
    __asm__("sq %1,%0" : "=m"(*(s128 *)&self->targetName)
            : "r"(first), "m"(self->offset));
    second = M2C_FIELD(source, s128 *, 0xA0);
    /* matching device: split the vtable address around the pointer clear. */
    __asm__("lui %0,%%hi(%1)" : "=r"(vt)
            : "i"(TexScrollEntity_vtable), "m"(*(s128 *)&self->targetName));
    __asm__("sw $0,%0" : "=m"(self->target) : "r"(vt), "r"(second));
    __asm__("addiu %0,%0,%%lo(%1)" : "+r"(vt) : "i"(TexScrollEntity_vtable));
    self->vtable = vt;
    self->speed = second;
    *(s32 *)&self->delay = 0;
    *(s128 *)((u8 *)&self->targetName + 16) = M2C_FIELD(source, s128 *, 0x50);
    *(s128 *)&self->type = M2C_FIELD(source, s128 *, 0x60);
    *(s128 *)((u8 *)&self->type + 16) = M2C_FIELD(source, s128 *, 0x70);
    *(s128 *)&self->f80 = M2C_FIELD(source, s128 *, 0x80);
    *(s128 *)((u8 *)&self->f80 + 16) = M2C_FIELD(source, s128 *, 0x90);
    self->target = Scene_findModel((void *)SceneManager_getFirst((void ****)getSceneManager()), name);
}
