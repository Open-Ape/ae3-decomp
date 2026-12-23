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
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044C39C(v4sf);
f32 func_0044C3A8(v4sf);
f32 func_0044C3B8(v4sf);
s128 func_0044C3C8(s128, f32);
v4sf func_0044C3DC(u128, u128);
f32 fastSin(f32);
f32 fastCos(f32);
Matrix *func_00359E74(Matrix *, u128);
}

static inline u128 AxisAngle(u128 axis, f32 rad)
{
    f32 half = rad * 0.5f;
    f32 sn = fastSin(half);
    v4sf xyz = F(axis);
    u128 scaled = Q(__builtin_mips5900_vmulf(15, xyz, sn, xyz));
    return func_0044C3C8(scaled, fastCos(half));
}

static inline u128 Euler(u128 angle)
{
    u128 axis = (u128)func_0044BD3C(1.0f,0.0f,0.0f,0.0f);
    u128 x = AxisAngle(axis, func_0044C39C(F(angle)));
    axis = (u128)func_0044BD3C(0.0f,1.0f,0.0f,0.0f);
    u128 y = AxisAngle(axis, func_0044C3A8(F(angle)));
    axis = (u128)func_0044BD3C(0.0f,0.0f,1.0f,0.0f);
    u128 z = AxisAngle(axis, func_0044C3B8(F(angle)));
    return Q(func_0044C3DC(Q(func_0044C3DC(z, y)), x));
}

static inline Matrix Rotation(u128 q)
{
    Matrix tmp;
    return *func_00359E74(&tmp, q);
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
extern u128 D_0071BBC0;
extern char D_0071B4F8[], D_0071B500[];
void func_00606C70(State_dash_ball *);
void func_0037B08C(void *);
Component *func_0037B2D4(void *, const char *);
Matrix *func_004585E0(Matrix *, u128);
v4sf *func_00441F70(Matrix *,const Matrix *, const Matrix *);
s32 func_0037EE30(s32 *, Matrix *, s32);
s32 func_0037EEF0(void *, u128);
void func_00285774(s32, u128, f32, Actor *, s32);
int getPlayer();
int func_0037E9BC(void *);
}

static inline Matrix Translate(u128 p)
{
    Matrix tmp;
    return *func_004585E0(&tmp,p);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r,&a,&b);
    return r;
}

extern "C" void State_dash_ball_onPreDraw(State_dash_ball *self)
{
    if (!self->initialized)
        func_00606C70(self);
    self->initialized++;
    func_0037B08C(self->data);
    Matrix m = Rotation(Euler(func_0037B2D4(self->data,D_0071B4F8)->vector)) * Translate(func_0037B2D4(self->data,D_0071B500)->vector);
    func_0037EE30(self->model,&m,0);
    func_0037EEF0(self->model,self->owner->position);
    func_00285774(1,self->owner->position,self->size,self->owner,0);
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
    func_0037E9BC(self->model);
}
