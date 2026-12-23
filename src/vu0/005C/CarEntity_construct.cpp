/* matching device: -mvu0-use-vf1-vf31 makes the vector register file available. */
#include "game/entity/CarEntity.h"
#include "m2c_ee_packed.h"
typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Name {
    s128 q[2];
    Name() { ((v4si *)q)[0] = (v4si)(s128)0; ((v4si *)q)[1] = (v4si)(s128)0; }
};

static inline bool Eq128(s128 a, s128 b)
{
    u64 bits = (u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: the all-lanes test keeps its result in a register before the branch. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

/* matching device: VF0 is the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Vec4 { u128 q; Vec4() {} };
struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Model { u8 pad[0xFC]; s32 fFC; };
struct Place { Vec4 position, normal; };
struct Quad { u8 data[0x60]; };
struct Track { char pad[3]; bool active; char data[0x7C]; };
struct Marker {
    Vec4 p,axis;
    Model *model;
    Marker(Model *m, u128 o, u128 a) { p.q = o; axis.q = a; model = m; }
};
extern "C" {
extern char D_00717078[], D_00717080[];
extern void *CarEntity_vtable[], *D_006B47F8[];
void Entity_construct_base(void *,const char *,u32,void *,s32);
void func_00372418(void ***);
void ***func_00281870();
s32 func_0028197C(void ***,const Name &);
Name Octaword_fromText(const char *);
Model *func_0027F8CC(s32,Name *,const Matrix &,s32);
void Timer_set(f32 *,f32);
void func_00441F40(Matrix *);
void func_00377FA4(Track *);
void func_00377EF0(char *,int);
void func_00377E50(Track *,Name *,int);
void func_0023C3D8(s32,Name *);
s32 *func_0025F0CC();
s32 func_0025F14C(s32 *,Name *);
void func_003809E8(void **,Name,Name,Name,f32);
void func_00380024(void **,f32);
void **func_0023F4A0();
s32 func_0023F6C4(void **,Name *,Model *);
void **func_002410F8();
/* matching device: this caller also passes the name and the model. */
void func_00241200(s32 *,Name *,Model *);
void func_005CB68C(CarEntityPoint *,Place *);
void func_003724E4(CarEntityLink *);
void func_005CB808(Quad *,CarEntityPoint *,CarEntityPoint *,CarEntityPoint *,CarEntityPoint *);
void CarEntity_construct(CarEntity *,CarEntitySettings *);
}

static inline bool hasNoMonkey(const CarEntity *self)
{
    return Eq128(self->settings.monkey.lo, 0) && Eq128(self->settings.monkey.hi, 0);
}

static inline s32 hasAnimation(const CarEntity *self, const Name &k)
{
    u64 bits = (u64)m2c_ee_ppach(0, m2c_ee_pceqw(self->settings.animation.lo, (s128)((const v4si *)&k)[0]));
    s32 first, both;
    /* matching device: same lane test as Eq128; the unused second output
       keeps the clear of `both` after the test. */
    asm("sltiu %0,%2,1" : "=r"(first), "=r"(both) : "r"(~bits));
    both = 0;
    if (first) both = Eq128(self->settings.animation.hi, (s128)((const v4si *)&k)[1]);
    return both ^ 1;
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Matrix Identity()
{
    Matrix m;
    v2di z = (v2di)(__int128_t)0;
    u128 r3 = (u128)__builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((v2di)r3, z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.r[3].q = (u128)r3;
    m.r[1].q = (u128)r1;
    m.r[0].q = (u128)r0;
    m.r[2].q = (u128)r2;
    return Matrix(m);
}

static inline void link(CarEntityPoint *p,CarEntityPoint *x,CarEntityPoint *y)
{
    p->links[0].to = (v4sf *)x;
    p->links[1].to = (v4sf *)y;
    func_003724E4(&p->links[0]);
    func_003724E4(&p->links[1]);
}

void CarEntity_construct(CarEntity *self,CarEntitySettings *p)
{
    v4si offset;
    Entity_construct_base(self,D_00717078,0x430,&p->name,5);
    *(void **)self = CarEntity_vtable;
    func_00372418((void ***)&self->car);
    self->trigger.vtable = D_006B47F8;
    self->trigger.on = false;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.time = 0;
    self->trigger.next = false;
    self->settings = *p;
    self->model = func_0027F8CC(func_0028197C(func_00281870(),Octaword_fromText(D_00717080)),(Name *)&p->model,Identity(),0);
    f32 one = 1.0f;
    self->marker.model = self->model;
    u128 origin = pack(0.0f,0.0f,0.0f,one);
    (u128 &)self->marker.position = origin;
    (u128 &)self->marker.axis = pack(0.0f,0.0f,one,0.0f);
    Timer_set(&self->time,0.0f);
    Timer_set(&self->f208,1000.0f);
    func_00441F40((Matrix *)self->world);
    func_00441F40((Matrix *)self->drag);
    Timer_set(&self->dragTime,0.0f);
    self->path = 0;
    Timer_set(&self->animationTime,0.0f);
    self->surface = 0;
    Timer_set(&self->pathTime,0.0f);
    Timer_set(&self->swayAngle,0.0f);
    self->lastPosition = vz;
    self->yaw = 0.0f;
    self->started = false;
    self->links = 0;
    self->linksEnd = 0;
    self->linksLimit = 0;
    self->f2E4 = 0;
    self->f2E8 = 0;
    self->link = 0;
    self->frames = 0;
    self->phase = 0;
    self->f2F8 = 0.0f;
    self->f2FC = 0.0f;
    self->f300 = 0.0f;
    self->f304 = 0;
    Timer_set(&self->hitTime,0.0f);
    self->hit = false;
    Timer_set(&self->bobTime,0.0f);
    self->height = 0.0f;
    self->heightSpeed = 0.0f;
    self->hidden = false;
    self->moved = 0.0f;
    self->jumpTriggerOn = false;
    self->onGround = false;
    func_00441F40((Matrix *)self->lastWorld);
    self->f3A0 = 0;
    func_00377FA4((Track *)self->transmitter);
    func_00377EF0((char *)self->transmitter,(s32)self);
    Name *monkey = (Name *)&self->settings.monkey;
    if (!hasNoMonkey(self)) {
        ((Track *)self->transmitter)->active = true;
        func_00377E50((Track *)self->transmitter,monkey,1);
    }
    self->points[0] = self->points[1] = self->points[2] = self->points[3] = 0;
    *(Matrix *)self->lastWorld = Identity();
    self->ground = self->f340 = vz;
    self->sway = 0.0f;
    /* matching device: an unused local keeps the retail stack slot of `angle`. */
    s32 spare[4];
    f32 angle;
    Timer_set(&angle,self->settings.startTime);
    self->pathTime = angle;
    Name *name = (Name *)&self->settings.animation;
    if (hasAnimation(self,Name())) func_0023C3D8(((Model *)self->model)->fFC,name);
    /* The original reads offset before it is set here: only the loop below sets it. */
    *(Marker *)&self->marker = Marker((Model *)self->model,origin,(u128)offset);
    self->pathId = func_0025F14C(func_0025F0CC(),(Name *)&p->path);
    if (self->pathId != -1) {
        void **item = (void **)::operator new(0x30);
        func_003809E8(item,*(Name *)&p->tripBehavior,*(Name *)&p->path,Name(),p->startTime);
        self->path = item;
        func_00380024(item,self->settings.speed);
    }
    func_0023F6C4(func_0023F4A0(),(Name *)&p->model,(Model *)self->model);
    func_00241200((s32 *)func_002410F8(),(Name *)&p->model,(Model *)self->model);
    *(Matrix *)self->world = Identity();
    *(Matrix *)self->drag = *(Matrix *)self->world;
    if (self->settings.monkeyCar) {
        s128 center = pack(-493.0f,-35.0f,1469.0f,one);
        f32 width = 10.0f;
        f32 depth = 10.0f;
        for (int i=0;i<4;++i) {
            if (i == 0) offset = (v4si)pack(-10.0f,0.0f,depth,0.0f);
            else if (i == 1) offset = (v4si)pack(width,0.0f,depth,0.0f);
            else if (i == 2) offset = (v4si)pack(-10.0f,0.0f,-10.0f,0.0f);
            else if (i == 3) offset = (v4si)pack(width,0.0f,-10.0f,0.0f);
            v4sf v = __builtin_mips5900_vadd(15,(v4sf)center,(v4sf)offset,v);
            Place pos;
            pos.position.q = (u128)v;
            s128 q = pos.position.q;
            pos.position.q = m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(0x3F800000,q)),q);
            CarEntityPoint *node = new CarEntityPoint;
            func_005CB68C(node,&pos);
            self->points[i] = node;
        }
        link(self->points[0],self->points[1],self->points[2]);
        link(self->points[1],self->points[0],self->points[3]);
        link(self->points[2],self->points[0],self->points[3]);
        link(self->points[3],self->points[1],self->points[2]);
        Quad *quad = new Quad;
        func_005CB808(quad,self->points[0],self->points[1],self->points[2],self->points[3]);
        self->surface = quad;
        self->points[0]->fixed = self->points[1]->fixed = true;
    }
}
