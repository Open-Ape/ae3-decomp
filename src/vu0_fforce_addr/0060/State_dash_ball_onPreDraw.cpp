/* matching device: -fforce-addr for instruction selection and scheduling */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack floating point lanes without scalar stores */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};


extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32);
f32 simd_getX(v4sf);
f32 simd_getY(v4sf);
f32 simd_getZ(v4sf);
s128 simd_withW(s128, f32);
v4sf simd_multiplyQuaternions(u128, u128);
f32 fastSin(f32);
f32 fastCos(f32);
Matrix *Matrix_fromQuaternion(Matrix *, u128);
}

static inline u128 AxisAngle(u128 axis, f32 rad)
{
    f32 half = rad * 0.5f;
    f32 sn = fastSin(half);
    v4sf xyz = F(axis);
    u128 scaled = Q(__builtin_mips5900_vmulf(15, xyz, sn, xyz));
    return simd_withW(scaled, fastCos(half));
}

static inline u128 Euler(u128 angle)
{
    u128 axis = (u128)simd_Vector_make(1.0f,0.0f,0.0f,0.0f);
    u128 x = AxisAngle(axis, simd_getX(F(angle)));
    axis = (u128)simd_Vector_make(0.0f,1.0f,0.0f,0.0f);
    u128 y = AxisAngle(axis, simd_getY(F(angle)));
    axis = (u128)simd_Vector_make(0.0f,0.0f,1.0f,0.0f);
    u128 z = AxisAngle(axis, simd_getZ(F(angle)));
    return Q(simd_multiplyQuaternions(Q(simd_multiplyQuaternions(z, y)), x));
}

static inline Matrix Rotation(u128 q)
{
    Matrix tmp;
    return *Matrix_fromQuaternion(&tmp, q);
}


struct Actor {
    u8 pad[0x30];
    u128 position;
};
struct Component {
    u8 pad[0x80];
    u128 vector;
};
struct State_dash_ball {
    u8 pad[0x14];
    Actor *owner;
    u8 gap[0x34];
    s32 initialized;
    u8 flag;
    f32 size;
    s32 *model;
    u8 data[1];
};
struct State {
    Actor *owner;
    s32 count;
    s32 entries[32];
};
struct Registry {
    virtual void a() = 0;
    virtual void b() = 0;
    virtual State *lookup(u128) = 0;
};

extern "C" {
extern u128 D_0071BBC0; /* "iDashBall" */
extern char D_0071B4F8[], D_0071B500[];
void State_dash_ball_findNextBalls(State_dash_ball *);
void ValueInterfaceMap_preDraw(void *);
Component *ValueInterfaceMap_get(void *, const char *);
Matrix *matrix_setScaling(Matrix *, u128);
v4sf *Matrix_multiply(Matrix *,const Matrix *, const Matrix *);
s32 EntityModel_setExtraMatrix(s32 *, Matrix *, s32);
s32 EntityModel_setPosition(void *, u128);
void collision_addSphere(s32, u128, f32, Actor *, s32);
int getPlayer();
int EntityModel_preDraw(void *);
}

static inline Matrix Translate(u128 p)
{
    Matrix tmp;
    return *matrix_setScaling(&tmp,p);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r,&a,&b);
    return r;
}

extern "C" void State_dash_ball_onPreDraw(State_dash_ball *self)
{
    if (!self->initialized)
        State_dash_ball_findNextBalls(self);
    self->initialized++;
    ValueInterfaceMap_preDraw(self->data);
    Matrix m = Rotation(Euler(ValueInterfaceMap_get(self->data,D_0071B4F8)->vector)) * Translate(ValueInterfaceMap_get(self->data,D_0071B500)->vector);
    EntityModel_setExtraMatrix(self->model,&m,0);
    EntityModel_setPosition(self->model,self->owner->position);
    collision_addSphere(1,self->owner->position,self->size,self->owner,0);
    if (self->flag != 1) {
        State *state = ((Registry *)getPlayer())->lookup(D_0071BBC0);
        if (self->owner == state->owner) {
            state->owner = 0;
            state->count = 0;
            u32 i = 0;
            do {
                state->entries[i] = 0;
                ++i;
            } while (i < 32);
        }
    }
    self->flag = 0;
    EntityModel_preDraw(self->model);
}
