#include "common.h"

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

extern "C" void func_00441F40(void *);
struct Matrix {
    Vec4 r[4];
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044C39C(v4sf);
f32 func_0044C3A8(v4sf);
f32 func_0044C3B8(v4sf);
s128 func_0044C3C8(s128, f32);
v4sf func_0044C3DC(v4sf, v4sf);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix *func_00359E74(Matrix *, v4sf);
}

static inline s128 AxisAngle(s128 axis, f32 rad)
{
    f32 half = rad * 0.5f;
    f32 sn = func_0036DA14(half);
    v4sf xyz = F(axis);
    s128 scaled = Q(__builtin_mips5900_vmulf(15, xyz, sn, xyz));
    return func_0044C3C8(scaled, func_0036DBF4(half));
}

static inline s128 Euler(const volatile s128 &angle)
{
    s128 axis = func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f);
    s128 x = AxisAngle(axis, func_0044C39C(F(angle)));
    axis = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 y = AxisAngle(axis, func_0044C3A8(F(angle)));
    axis = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    s128 z = AxisAngle(axis, func_0044C3B8(F(angle)));
    return Q(func_0044C3DC(func_0044C3DC(F(z), F(y)), F(x)));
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
struct State {
    u8 pad[4];
    f32 angle;
    u8 gap8[0x88];
    u8 active;
};
struct Stage {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual State *find(s128) = 0;
};
extern "C" {
extern char D_00715B48[];
extern s128 D_00715AD0;
s32 func_005BD1AC();
void func_0037C0D8(const char *);
u8 func_0037BBAC(const char *);
f32 func_004748AC(v4sf, v4sf);
Stage *func_00221644();
State *func_005BD168(Object *);
void func_0028572C(s32, s128, const Matrix &, s128, Object *, s32);
}

extern "C" void func_005BCD4C(Object *self)
{
    if (!func_005BD1AC())
        return;
    func_0037C0D8(self->name);
    if (func_0037BBAC(D_00715B48))
        return;
    v4sf target = self->target;
    v4sf d = __builtin_mips5900_vsub(15, self->position, target, target);
    f32 length = __builtin_sqrtf(func_004748AC(d, d));
    s128 size = MakeVec4(2.0f, length, 2.0f, 0.0f);
    f32 origin = 0.0f;
    s128 position = Q(self->position);
    Stage *stage = func_00221644();
    State *state = 0;
    if (stage)
        state = stage->find(D_00715AD0);
    /* matching device: make the conditional lookup result an input at the join. */
    __asm__ volatile("" : : "r"(state));
    /* The caller assumes that this lookup succeeds. */
    if (state->active)
        self->angle = func_005BD168(self)->angle;
    Matrix m, tmp;
    /* matching device: reload the Euler vector for each of the three axis calls. */
    volatile s128 angle = MakeVec4(origin, self->angle, 0.0f, 0.0f);
    s128 q = Euler(angle);
    func_00441F40(&tmp);
    m = *func_00359E74(&tmp, F(q));
    func_0028572C(16, position, m, size, self, 0);
}
