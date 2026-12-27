/* matching device: compile with -Os -G0 -mvu0-use-vf1-vf31 -fforce-addr for the EE instruction schedule. */
#include "game/entity/HugeSpecterEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: the VU constant has xyz zero and w one. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the low two float words. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the high two float words. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw(zw, xy));
}

struct Vec4 { u128 q; };
struct Matrix;
extern "C" void Matrix_construct(void *);
struct Matrix {
    Vec4 r[4];
};

extern "C" {
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, u128);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 simd_getX(v4sf);
f32 simd_getY(v4sf);
f32 simd_getZ(v4sf);
s128 simd_withW(s128, f32);
v4sf simd_multiplyQuaternions(v4sf, v4sf);
f32 fastSin(f32);
f32 fastCos(f32);
}

static inline u128 AxisQuat(u128 axis, f32 half)
{
    f32 s = fastSin(half);
    v4sf v = __builtin_mips5900_vmulf(15, F(axis), s, __builtin_mips5900_vpromotef(s));
    return simd_withW(Q(v), fastCos(half));
}

static inline u128 Euler(u128 a)
{
    /* matching device: hold the first quaternion across the other two rotations. */
    register u128 qx asm("s5") = AxisQuat(simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f), simd_getX(F(a)) * 0.5f);
    /* matching device: retain the selected result register. */
    __asm__("" : "+r"(qx));
    u128 qy = AxisQuat(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), simd_getY(F(a)) * 0.5f);
    u128 qz = AxisQuat(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), simd_getZ(F(a)) * 0.5f);
    return Q(simd_multiplyQuaternions(simd_multiplyQuaternions(F(qz), F(qy)), F(qx)));
}

static inline Matrix Rotation(u128 q)
{
    Matrix tmp;
    Matrix_construct(&tmp);
    return *Matrix_fromQuaternion(&tmp, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

typedef simd::Octaword Name;
struct Model { u8 data[0xE0]; };
struct Pose { u128 row[7]; };
struct Config {
    Name first,second;
    u128 pad;
    Pose pose;
    u128 last;
};
struct State { void *vptr; u8 p[0x3C]; f32 time; u8 end[0xC]; };
struct Controller { void *ptr; };
struct Vector { Model **first, **last, **end; };
extern "C" {
void Entity_construct_base(HugeSpecterEntity *,const char *,s32,HugeSpecterEntitySettings *,s32);
void MessagePipe_construct(void *);
void luaParam_setNamespace(const char *);
void EntityModelSettings_construct(Config *,HugeSpecterEntity *);
void EntityTransform_constructFromName(Pose *,Name *,int);
void EntityModel_construct(Model *,Config *);
void vector_pushBack_EntityModel(Vector *,Model **);
void EntityModel_playMotion(Model *,Name *,f32);
void EntityModel_setLooping(Model *,int);
void EntityModel_setDebugTextOn(Model *,int);
f32 HugeSpecterEntity_getYawToPlayer(HugeSpecterEntity *);
s32 EntityModel_setExtraMatrix(Model *,Matrix *,s32);
void EntityStateMachineHandle_construct(Controller *,HugeSpecterEntity *);
void Octaword_fromText(Name *,const char *);
void EntityState_construct_base(State *,Name *);
void EntityStateMachine_change(Controller *,State *);
void Timer_set(f32 *,f32);
f32 luaParam_getNumber(const char *,f32);
extern char HugeSpecterEntity_vtable[];
extern char GDownChop_vtable[];
extern char HugeSpecter_IdleState_vtable[];
extern char D_00718AF8[];
extern char D_00718B08[];
extern char D_00718B18[];
extern char D_00718B28[];
extern char D_00718B38[];
extern char D_00718B48[];
extern char D_00718B58[];
extern char D_00718B68[];
extern char D_00718B70[];
extern char D_00718B78[];
extern char D_00718B80[];
extern char D_00718B88[];
extern char D_00718B90[];

}
extern "C" void HugeSpecterEntity_construct(HugeSpecterEntity *incoming_self,HugeSpecterEntitySettings *params)
{
    HugeSpecterEntity *self = incoming_self;
    Entity_construct_base(self,D_00718AF8,sizeof(HugeSpecterEntity),params,5);
    *(void **)self = HugeSpecterEntity_vtable;
    self->settings = *params;
    self->models = 0;
    self->modelsEnd = 0;
    self->modelsLimit = 0;
    MessagePipe_construct(self->messages);
    Vector *modelsPtr = (Vector *)&self->models;
    self->spin = 0;
    Model **secondPtr = (Model **)&self->secondModel;
    luaParam_setNamespace(D_00718B08);
    Model **firstPtr = (Model **)&self->firstModel;
    Name *names = (Name *)&self->settings;
    /* matching device: leave room for the allocator before the reusable pose slots. */
    v4si unused[1];
    union { Config cfg; Matrix rotation; } space;
    union { Pose pose; Matrix m; } output;
    Name temp;
    {
        Config &cfg = space.cfg;
        Pose &pose = output.pose;
        /* matching device: keep each model in s0 across initialization. */
        register Model *model asm("s0");
        EntityModelSettings_construct(&cfg,self);
        Model **thirdPtr = (Model **)&self->thirdModel;
        temp = names[1];
        EntityTransform_constructFromName(&pose,&temp,1);
        cfg.pose = pose;
        cfg.first = names[2];
        cfg.second = names[4];
        model = new Model;
        EntityModel_construct(model,&cfg);
        self->secondModel = model;
        vector_pushBack_EntityModel(modelsPtr,secondPtr);
        temp = cfg.second;
        EntityModel_playMotion((Model *)self->secondModel,&temp,0.0f);
        EntityModelSettings_construct(&cfg,self);
        temp = names[1];
        EntityTransform_constructFromName(&pose,&temp,1);
        cfg.pose = pose;
        temp.hi = temp.lo = 0;
        cfg.first = names[3];
        cfg.second = temp;
        model = new Model;
        EntityModel_construct(model,&cfg);
        self->firstModel = model;
        vector_pushBack_EntityModel(modelsPtr,firstPtr);
        EntityModelSettings_construct(&cfg,self);
        temp = names[1];
        EntityTransform_constructFromName(&pose,&temp,1);
        cfg.pose = pose;
        cfg.first = names[6];
        cfg.second = names[7];
        model = new Model;
        EntityModel_construct(model,&cfg);
        self->thirdModel = model;
        vector_pushBack_EntityModel(modelsPtr,thirdPtr);
        temp = cfg.second;
        EntityModel_playMotion((Model *)self->thirdModel,&temp,1.0f);

        EntityModel_setLooping((Model *)self->thirdModel,1);
        EntityModel_setDebugTextOn((Model *)self->thirdModel,1);
    }
    self->yaw = HugeSpecterEntity_getYawToPlayer(self);
    self->turnSpeed = 0;
    self->goalYaw = 0;
    self->yawSpeed = 0;
    u128 q = Euler(MakeVec4(0,self->yaw,0,0));
    Matrix_construct(&space.rotation);
    Matrix &m = output.m;
    m = *Matrix_fromQuaternion(&space.rotation, q);
    EntityModel_setExtraMatrix((Model *)self->firstModel,&m,1);
    EntityModel_setExtraMatrix((Model *)self->secondModel,&m,1);
    Controller *c = new Controller;
    EntityStateMachineHandle_construct(c,self);
    self->states = (void **)c;
    State *p = new State;
    Octaword_fromText(&temp,D_00718B18);
    EntityState_construct_base(p,&temp);
    p->vptr = GDownChop_vtable;
    p->time = 0;
    EntityStateMachine_change((Controller *)self->states,p);
    c = new Controller;
    EntityStateMachineHandle_construct(c,self);
    self->turnStates = (void **)c;
    p = new State;
    Octaword_fromText(&temp,D_00718B28);
    EntityState_construct_base(p,&temp);
    p->vptr = HugeSpecter_IdleState_vtable;
    Timer_set(&p->time,0.0f);
    EntityStateMachine_change((Controller *)self->turnStates,p);
    self->lift = 0;
    self->sway = vz;
    {
        f32 x = luaParam_getNumber(D_00718B38,0.0f);
        f32 y = luaParam_getNumber(D_00718B48,0.0f);
        f32 z = luaParam_getNumber(D_00718B58,0.0f);
        self->swayAngles = F(MakeVec4(x,y,z,0.0f));
    }
    {
        f32 x = luaParam_getNumber(D_00718B68,0.0f);
        f32 y = luaParam_getNumber(D_00718B70,0.0f);
        f32 z = luaParam_getNumber(D_00718B78,0.0f);
        self->swayStep = F(MakeVec4(x,y,z,0.0f));
    }
    {
        f32 x = luaParam_getNumber(D_00718B80,0.0f);
        f32 y = luaParam_getNumber(D_00718B88,0.0f);
        f32 z = luaParam_getNumber(D_00718B90,0.0f);
        self->swayWidth = F(MakeVec4(x,y,z,0.0f));
    }
    self->wave = 0.0f;
}
