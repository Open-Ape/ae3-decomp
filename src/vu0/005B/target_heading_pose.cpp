#include "common.h"
#include "game/entity/parts.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline s128 Q(v4sf a) { return (s128)a; }
static inline s128 Q(v4si a) { return (s128)a; }
static inline v4sf F(s128 a) { return (v4sf)a; }

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    s128 zw;
    /* matching device: interleave the two low float lanes */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: interleave the two high float lanes */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    s128 q;
};

extern "C" void Matrix_construct(void *);
struct Matrix {
    Vec4 r[4];
};

extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32);
f32 simd_getX(v4sf);
f32 simd_getY(v4sf);
f32 simd_getZ(v4sf);
s128 simd_withW(s128, f32);
v4sf simd_multiplyQuaternions(v4sf, v4sf);
f32 fastSin(f32);
f32 fastCos(f32);
Matrix *Matrix_fromQuaternion(Matrix *, v4sf);
}

static inline s128 AxisAngle(s128 axis, f32 rad)
{
    f32 half = rad * 0.5f;
    f32 sn = fastSin(half);
    v4sf xyz = F(axis);
    s128 scaled = Q(__builtin_mips5900_vmulf(15, xyz, sn, xyz));
    return simd_withW(scaled, fastCos(half));
}

static inline s128 Euler(const volatile s128 &angle)
{
    s128 axis = simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f);
    s128 x = AxisAngle(axis, simd_getX(F(angle)));
    axis = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    s128 y = AxisAngle(axis, simd_getY(F(angle)));
    axis = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    s128 z = AxisAngle(axis, simd_getZ(F(angle)));
    return Q(simd_multiplyQuaternions(simd_multiplyQuaternions(F(z), F(y)), F(x)));
}

/* Fields inferred from the distance, angle and stage lookup operations. */
struct Object {
    u8 pad[0x10];
    char name[0x1F0];
    v4sf position;
    u8 gap210[0x60];
    v4sf target;
    u8 gap280[0x84];
    f32 angle;
};
extern "C" {
extern char D_00715B48[];
extern s128 D_00715AD0; /* "bar_interface" */
s32 bar_isPlayerMovingNormally();
void luaParam_setNamespace(const char *);
u8 luaParam_getFlag(const char *);
f32 Vector_dot(v4sf, v4sf);
Entity *getPlayer();
BarPart *bar_getPlayerPart(Object *);
void collision_addBox(s32, s128, const Matrix &, s128, Object *, s32);
}

/* Adds a thin box along the pole to the collisions of this frame, unless the setting not_add_static_collidee is on or
 * the player is in a special action. */
extern "C" void BarEntity_addStaticCollidee(Object *self)
{
    if (!bar_isPlayerMovingNormally())
        return;
    luaParam_setNamespace(self->name);
    if (luaParam_getFlag(D_00715B48))
        return;
    v4sf target = self->target;
    v4sf d = __builtin_mips5900_vsub(15, self->position, target, target);
    f32 length = __builtin_sqrtf(Vector_dot(d, d));
    s128 size = MakeVec4(2.0f, length, 2.0f, 0.0f);
    f32 origin = 0.0f;
    s128 position = Q(self->position);
    Entity *stage = getPlayer();
    BarPart *bar = 0;
    if (stage)
        bar = (BarPart *)stage->query(D_00715AD0);
    /* matching device: make the conditional lookup result an input at the join. */
    __asm__ volatile("" : : "r"(bar));
    /* The caller assumes that this lookup succeeds. */
    if (bar->held)
        self->angle = bar_getPlayerPart(self)->yaw;
    Matrix m, tmp;
    /* matching device: reload the Euler vector for each of the three axis calls. */
    volatile s128 angle = MakeVec4(origin, self->angle, 0.0f, 0.0f);
    s128 q = Euler(angle);
    Matrix_construct(&tmp);
    m = *Matrix_fromQuaternion(&tmp, F(q));
    collision_addBox(16, position, m, size, self, 0);
}
