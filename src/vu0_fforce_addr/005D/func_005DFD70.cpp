/* matching device: compile with -Os -G0 -mvu0-use-vf1-vf31 -fforce-addr for the EE instruction schedule. */
#include "common.h"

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
extern "C" void func_00441F40(void *);
struct Matrix {
    Vec4 r[4];
};

extern "C" {
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, u128);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044C39C(v4sf);
f32 func_0044C3A8(v4sf);
f32 func_0044C3B8(v4sf);
s128 func_0044C3C8(s128, f32);
v4sf func_0044C3DC(v4sf, v4sf);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}

static inline u128 AxisQuat(u128 axis, f32 half)
{
    f32 s = func_0036DA14(half);
    v4sf v = __builtin_mips5900_vmulf(15, F(axis), s, __builtin_mips5900_vpromotef(s));
    return func_0044C3C8(Q(v), func_0036DBF4(half));
}

static inline u128 Euler(u128 a)
{
    /* matching device: hold the first quaternion across the other two rotations. */
    register u128 qx asm("s5") = AxisQuat(func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f), func_0044C39C(F(a)) * 0.5f);
    /* matching device: retain the selected result register. */
    __asm__("" : "+r"(qx));
    u128 qy = AxisQuat(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), func_0044C3A8(F(a)) * 0.5f);
    u128 qz = AxisQuat(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), func_0044C3B8(F(a)) * 0.5f);
    return Q(func_0044C3DC(func_0044C3DC(F(qz), F(qy)), F(qx)));
}

static inline Matrix Rotation(u128 q)
{
    Matrix tmp;
    func_00441F40(&tmp);
    return *func_00359E74(&tmp, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

struct Params { u64 q[32]; } __attribute__((aligned(16)));
struct Name { u128 x,y; };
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
struct Obj {
    void *vtable;
    u8 pad[0x5C];
    Params params;
    Vector models;
    Model *a,*b,*c;
    f32 yaw,speed,angle,t;
    Controller *first;
    s32 field;
    Controller *second;
    u8 data[8];
    f32 timer;
    s32 state;
    v4sf delta;
    u128 angles,step,scale;
    f32 end;
};
extern "C" {
void func_0020AE70(Obj *,const char *,s32,Params *,s32);
void func_0037D5C0(void *);
void func_0037C0D8(const char *);
void func_0037E7A8(Config *,Obj *);
void func_00379B9C(Pose *,Name *,int);
void func_0037F5DC(Model *,Config *);
void func_005DEFEC(Vector *,Model **);
void func_0037F180(Model *,Name *,f32);
void func_0037F0B4(Model *,int);
void func_0037F25C(Model *,int);
f32 func_005E07BC(Obj *);
s32 func_0037EE30(Model *,Matrix *,s32);
void func_00378AEC(Controller *,Obj *);
void func_0035AB88(Name *,const char *);
void func_00378100(State *,Name *);
void func_00378820(Controller *,State *);
void func_0037A6DC(f32 *,f32);
f32 func_0037B960(const char *,f32);
extern char D_006B5298[];
extern char D_006B52D0[];
extern char D_006B5308[];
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
extern "C" void func_005DFD70(Obj *incoming_self,Params *params)
{
    Obj *self = incoming_self;
    func_0020AE70(self,D_00718AF8,0x200,params,5);
    self->vtable = D_006B5298;
    self->params = *params;
    self->models.first = 0;
    self->models.last = 0;
    self->models.end = 0;
    func_0037D5C0(self->data);
    Vector *modelsPtr = &self->models;
    self->state = 0;
    Model **bPtr = &self->b;
    func_0037C0D8(D_00718B08);
    Model **aPtr = &self->a;
    Name *names = (Name *)&self->params;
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
        func_0037E7A8(&cfg,self);
        Model **cPtr = &self->c;
        temp = names[1];
        func_00379B9C(&pose,&temp,1);
        cfg.pose = pose;
        cfg.first = names[2];
        cfg.second = names[4];
        model = new Model;
        func_0037F5DC(model,&cfg);
        self->b = model;
        func_005DEFEC(modelsPtr,bPtr);
        temp = cfg.second;
        func_0037F180(self->b,&temp,0.0f);
        func_0037E7A8(&cfg,self);
        temp = names[1];
        func_00379B9C(&pose,&temp,1);
        cfg.pose = pose;
        temp.y = temp.x = 0;
        cfg.first = names[3];
        cfg.second = temp;
        model = new Model;
        func_0037F5DC(model,&cfg);
        self->a = model;
        func_005DEFEC(modelsPtr,aPtr);
        func_0037E7A8(&cfg,self);
        temp = names[1];
        func_00379B9C(&pose,&temp,1);
        cfg.pose = pose;
        cfg.first = names[6];
        cfg.second = names[7];
        model = new Model;
        func_0037F5DC(model,&cfg);
        self->c = model;
        func_005DEFEC(modelsPtr,cPtr);
        temp = cfg.second;
        func_0037F180(self->c,&temp,1.0f);

        func_0037F0B4(self->c,1);
        func_0037F25C(self->c,1);
    }
    self->yaw = func_005E07BC(self);
    self->speed = 0;
    self->angle = 0;
    self->t = 0;
    u128 q = Euler(MakeVec4(0,self->yaw,0,0));
    func_00441F40(&space.rotation);
    Matrix &m = output.m;
    m = *func_00359E74(&space.rotation, q);
    func_0037EE30(self->a,&m,1);
    func_0037EE30(self->b,&m,1);
    Controller *c = new Controller;
    func_00378AEC(c,self);
    self->second = c;
    State *p = new State;
    func_0035AB88(&temp,D_00718B18);
    func_00378100(p,&temp);
    p->vptr = D_006B52D0;
    p->time = 0;
    func_00378820(self->second,p);
    c = new Controller;
    func_00378AEC(c,self);
    self->first = c;
    p = new State;
    func_0035AB88(&temp,D_00718B28);
    func_00378100(p,&temp);
    p->vptr = D_006B5308;
    func_0037A6DC(&p->time,0.0f);
    func_00378820(self->first,p);
    self->timer = 0;
    self->delta = vz;
    {
        f32 x = func_0037B960(D_00718B38,0.0f);
        f32 y = func_0037B960(D_00718B48,0.0f);
        f32 z = func_0037B960(D_00718B58,0.0f);
        self->angles = MakeVec4(x,y,z,0.0f);
    }
    {
        f32 x = func_0037B960(D_00718B68,0.0f);
        f32 y = func_0037B960(D_00718B70,0.0f);
        f32 z = func_0037B960(D_00718B78,0.0f);
        self->step = MakeVec4(x,y,z,0.0f);
    }
    {
        f32 x = func_0037B960(D_00718B80,0.0f);
        f32 y = func_0037B960(D_00718B88,0.0f);
        f32 z = func_0037B960(D_00718B90,0.0f);
        self->scale = MakeVec4(x,y,z,0.0f);
    }
    self->end = 0.0f;
}
