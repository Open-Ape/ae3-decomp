#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
struct V;
typedef struct { void *f0; void *f4; s32 (*f8)(struct V *); } VT;
typedef struct V { VT *vt; } V;
typedef struct { u8 pad[4]; V *v; } O;
typedef struct { u8 pad[0x40]; v4sf q40; v4sf q50; } P;
typedef struct { u8 pad[4]; V *o; u8 pad2[0x30]; P *p; u8 pad3[0x344]; s32 h380; u8 pad4[0x2FC]; void *h680; } T;
typedef struct { u8 pad[4]; T *t; } S;
v4sf entity_getNearestTargetPoint(void *, v4sf);

/* Aims 100 units straight ahead during a charge off the navigation mesh and at the closest point on the player
 * otherwise. */
v4sf ElephantMoveGuide_getTarget(S *s) {
    V *v = s->t->o;
    v4sf r;
    if (v->vt->f8(v) == 9 && s->t->h380 == 0) {
        P *p = s->t->p;
        v4sf scaled = p->q50;
        scaled = __builtin_mips5900_vmulf(15, scaled, 100.0f, scaled);
        r = __builtin_mips5900_vadd(15, p->q40, scaled, scaled);
    } else {
        r = entity_getNearestTargetPoint(s->t->h680, s->t->p->q40);
    }
    return r;
}
