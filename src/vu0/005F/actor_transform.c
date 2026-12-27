#include "m2c_ee_packed.h"

/* Provisional layouts. Form translation * rotation * scale for the shared
 * draw helper. The EE masked moves define xyz first and w from vf0 next.
 * No original vf1 lane survives. Empty asm constraints keep the retail
 * register allocation and store order across the matrix constructors. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");
typedef union { Vec v[4]; s128 q[4]; } Matrix;
typedef struct { s128 pos, rot, size; } Transform;
typedef struct { int unused[3], altFlags, pad; char *data; int reserved[10]; int flags; } Actor;
extern signed char D_0072C6C8;
extern char D_0072C6E0[];
int isDebugDisplayOn(Actor *);
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void DbgDraw_construct(char *);
void DbgDraw_setDepthWrite(char *, int);
void DbgDraw_setDepthTest(char *, int);
void Matrix_multiply(Matrix *, Matrix *, Matrix *);
void DbgDraw_addBox(char *, Matrix *, s128, int);

static inline s128 white(void)
{
    s128 pair = m2c_ee_ppacw_bits(1.0f, 1.0f);
    return m2c_ee_ppacw(pair, pair);
}

static inline s128 red(void)
{
    s128 zw, xy;
    __asm__("ppacw %0,%2,%3\n\tppacw %1,%3,%2" : "=&r"(zw), "=r"(xy) : "r"(1.0f), "r"(0.0f));
    return m2c_ee_ppacw(zw,xy);
}

#define DEFINE_TRANSFORM(fn, offset, enabled, tint) \
void fn(Actor *p) \
{ \
    Matrix rot, result, partial, translate, work, scale; \
    if (!isDebugDisplayOn(p) || !(enabled)) return; \
    Transform *tr = (Transform *)(p->data + offset); \
    s128 angle = tr->rot; \
    Matrix_construct(&result); \
    rot = *Matrix_fromQuaternion(&result, angle); \
    if (!D_0072C6C8) { \
        __asm__("" ::: "a0"); \
        DbgDraw_construct(D_0072C6E0); \
        D_0072C6C8 = 1; \
    } \
    DbgDraw_setDepthWrite(D_0072C6E0, 1); \
    DbgDraw_setDepthTest(D_0072C6E0, 1); \
    tr = (Transform *)(p->data + offset); \
    s128 pos = *(volatile s128 *)&tr->pos; \
    s128 color = tint; \
    Matrix_construct(&work); \
    register Vec point asm("vf1"); \
    point = __builtin_mips5900_vmove(7, (Vec)pos, point); \
    s128 y = m2c_ee_prot3w((s128)vz); \
    y = m2c_ee_pcpyud(0, y); \
    y = m2c_ee_pcpyud(y, 0); \
    point = __builtin_mips5900_vmove(8, vz, point); \
    s128 x = m2c_ee_prot3w(y); \
    s128 z = m2c_ee_prot3w(x); \
    work.q[1] = y; \
    work.q[0] = x; \
    __asm__("" : "+r"(z)); \
    work.q[2] = z; \
    work.v[3] = point; \
    translate.q[0] = x; \
    translate.q[1] = y; \
    translate.q[2] = z; \
    translate.v[3] = point; \
    Matrix_construct(&partial); \
    Matrix *out = &partial; \
    Matrix *left = &translate; \
    Matrix *right = &rot; \
    __asm__("" : "+r"(out)); \
    Matrix_multiply(out, left, right); \
    tr = (Transform *)(p->data + offset); \
    s128 size = tr->size; \
    Matrix_construct(&scale); \
    Vec v = (Vec)size; \
    Vec sz = __builtin_mips5900_vsub(11,v,v,v); \
    Vec sx = __builtin_mips5900_vsub(14,v,v,v); \
    v = __builtin_mips5900_vsub(13,v,v,v); \
    scale.v[1] = v; \
    scale.v[0] = sx; \
    scale.v[2] = sz; \
    work.v[3] = vz; \
    scale.v[3] = vz; \
    work.v[0] = sx; \
    work.v[1] = v; \
    work.v[2] = sz; \
    Matrix_construct(&result); \
    Matrix_multiply(&result, &partial, &work); \
    DbgDraw_addBox(D_0072C6E0, &result, color, 0); \
}

DEFINE_TRANSFORM(WaitingForComeInState_onDraw, 0xF40, (p->flags >> 3) & 3, red())
DEFINE_TRANSFORM(WaitingForGetOut_onDraw, 0xF40, (p->flags >> 3) & 3, red())
DEFINE_TRANSFORM(VInrangeEffective_onDraw, 0xF40, (p->altFlags >> 3) & 3, red())
DEFINE_TRANSFORM(RangeCamera_VIdleState_onDraw, 0xF40, 1, m2c_ee_vec4_bits(1,0,1,1))
DEFINE_TRANSFORM(RangeSwitch_VWaitingForTouchState_onPreDraw, 0x610, 1, m2c_ee_vec4_bits(0,1,0,1))
DEFINE_TRANSFORM(RangeSwitch_VWaitingForEscape_onPreDraw, 0x610, 1, white())
