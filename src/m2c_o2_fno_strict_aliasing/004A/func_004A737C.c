/* matching device: -O2 -G0 -fno-strict-aliasing schedules the initial stores. */
#include "common.h"

/* Layout inferred from the two name constructors and the four halfword sentinels. */
typedef struct { s128 lo, hi; } Name;
typedef struct Obj {
    s32 first, second;
    void *vt;
    struct Obj *self;
    u8 pad10[0x20];
    s32 values[5];
    s16 indices[4];
    u8 pad4C[4];
    Name names[2];
    s128 vector;
    u8 padA0[4];
    s32 fieldA4;
    u8 padA8[0x30];
    s32 enabled, fieldDC;
    u8 padE0[8];
    s32 index;
    _Bool active;
} Obj;

void Octaword_fromText(Name *, const char *);
extern u8 D_006AA828[];

void func_004A737C(Obj *obj)
{
    /* matching device: keep the saved base distinct from the incoming name base. */
    register Obj *self asm("s0") = obj;
    asm("" : "+r"(self));
    /* matching device: share the sentinel in t6 for all four stores. */
    register s32 none asm("t6") = -1;
    obj->vt = D_006AA828;
    /* matching device: finish the table store before writing the last index. */
    asm volatile("");
    /* matching device: clear the string argument between the last and first indices. */
    register const char *empty asm("a1");
    asm volatile("sh %2,%1\n\tmove %0,$0" : "=r"(empty), "=m"(self->indices[3]) : "r"(none));
    self->indices[1] = none;
    self->indices[2] = none;
    self->indices[0] = none;
    self->first = 0;
    self->second = 0;
    self->self = self;
    self->values[0] = 0;
    self->values[1] = 0;
    self->values[2] = 0;
    self->values[3] = 0;
    self->values[4] = 0;
    Octaword_fromText(&obj->names[0], empty);
    Octaword_fromText(&self->names[1], NULL);
    self->enabled = 1;
    self->active = 1;
    self->vector = 0;
    self->fieldA4 = 0;
    self->index = -1;
    /* matching device: keep the final clear after the index store. */
    asm volatile("" ::: "memory");
    self->fieldDC = 0;
}
