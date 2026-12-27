#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct { u8 pad[0x30]; v4sf f30; } R;
typedef struct { u8 pad[0x770]; u8 f770[0x88]; f32 f7F8; } T;
typedef struct { u8 pad[4]; T *f4; } S;
R *EntityHandle_get(void *);

/* Supplies the tracked entity's position with the configured height offset when the camera aims. */
v4sf enemy_Camera_EntityLookTarget_getPosition(S *p) {
    R *r = EntityHandle_get(p->f4->f770);
    v4sf o;
    return __builtin_mips5900_vadd(15, r->f30, (v4sf)Vec4(0.0f, p->f4->f7F8, 0.0f, 1.0f), o);
}
