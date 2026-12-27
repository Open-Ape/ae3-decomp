#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct { u8 pad[0x40]; v4sf q40; } O;
typedef struct { u8 pad[0x20]; O *f20; u8 pad2[0x678]; s32 f69C; } T;
typedef struct { u8 pad[4]; T *f4; } S;
v4sf entity_getNearestTargetPoint(s32, v4sf);

/* Returns the reflection of the nearest player point through the robot's position as a retreat destination. */
v4sf ShieldRobotRetreatGuide_getTarget(S *p) {
    T *t = p->f4;
    register v4sf v asm("vf2") = t->f20->q40; /* matching device: register pin */
    v4sf d, r;
    d = __builtin_mips5900_vmulf(15, v, 2.0f, d);
    r = entity_getNearestTargetPoint(t->f69C, v);
    return __builtin_mips5900_vsub(15, d, r, r);
}
