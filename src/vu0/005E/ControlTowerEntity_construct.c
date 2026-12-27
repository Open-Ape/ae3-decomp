#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ControlTowerEntity.h"

void Entity_construct_base(void *, const void *, s32, const void *, s32);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
extern void *D_006999C0;
extern M2C_UNK ControlTowerEntity_vtable;
extern M2C_UNK D_007198C0;
extern M2C_UNK D_007198D8;

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: store the constant VU vector directly. */
register v4sf unit asm("vf0");

void ControlTowerEntity_construct(ControlTowerEntity *self) {
    u8 sp[0x30] __attribute__((aligned(16)));

    *(Name *)(sp) = Octaword_fromText((const char *)&D_007198C0);
    Entity_construct_base(self, &D_007198D8, 0x90, sp, 5);
    D_006999C0 = self;
    *(s32 *)&self->begin = 0;
    *(s32 *)&self->end = 0;
    *(s32 *)&self->limit = 0;
    *(s32 *)&self->f68 = 0;
    self->vtable = &ControlTowerEntity_vtable;
    *(v4sf *)&self->playerPosition = unit;
    *(v4sf *)&self->playerMovement = unit;
    /* matching device: keep the surrounding instructions in order. */
    __asm__ volatile("");
    self->frames = 0;
}
