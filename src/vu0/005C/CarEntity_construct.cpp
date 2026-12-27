/* matching device: -mvu0-use-vf1-vf31 makes the vector register file available. */
#include "game/entity/CarEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"
typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Name {
    s128 q[2];
    Name() { ((v4si *)q)[0] = (v4si)(s128)0; ((v4si *)q)[1] = (v4si)(s128)0; }
};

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
extern void *CarEntity_vtable[], *CarTrigger_vtable[];
void Entity_construct_base(void *,const char *,u32,void *,s32);
void CarInterface_construct(void ***);
void ***getSceneManager();
s32 SceneManager_find(void ***,const Name &);
Name Octaword_fromText(const char *);
Model *Scene_createModel(s32,Name *,const Matrix &,s32);
void Timer_set(f32 *,f32);
void Matrix_construct(Matrix *);
void InfTransmitter_construct(Track *);
void InfTransmitter_setOwner(char *,int);
void InfTransmitter_setMonkey(Track *,Name *,int);
void Animator_setMotionByName(s32,Name *);
s32 *getMotionTable();
s32 MotionTable_find(s32 *,Name *);
void PathMotion_construct(void **,Name,Name,Name,f32);
void PathMotion_setSpeed(void **,f32);
void **getShapeFiles();
s32 ShapeFiles_applyTo(void **,Name *,Model *);
void **getCollisionMeshes();
/* matching device: this caller also passes the name and the model. */
void CollisionMeshes_attachTo(s32 *,Name *,Model *);
void CarEntityPoint_construct(CarEntityPoint *,Place *);
void CarEntityLink_measureLength(CarEntityLink *);
void CarEntitySurface_construct(Quad *,CarEntityPoint *,CarEntityPoint *,CarEntityPoint *,CarEntityPoint *);
void CarEntity_construct(CarEntity *,CarEntitySettings *);
}

static inline bool hasNoMonkey(const CarEntity *self)
{
    return emptyName(self->settings.monkey.lo) && emptyName(self->settings.monkey.hi);
}

static inline s32 hasAnimation(const CarEntity *self, const Name &k)
{
    u64 bits = equalWords(self->settings.animation.lo, (s128)((const v4si *)&k)[0]);
    s32 first, both;
    /* matching device: same lane test as Eq128; the unused second output
       keeps the clear of `both` after the test. */
    asm("sltiu %0,%2,1" : "=r"(first), "=r"(both) : "r"(~bits));
    both = 0;
    if (first) both = sameName(self->settings.animation.hi, (s128)((const v4si *)&k)[1]) != 0;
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
    p->links[0].to = (simd::Vector *)x;
    p->links[1].to = (simd::Vector *)y;
    CarEntityLink_measureLength(&p->links[0]);
    CarEntityLink_measureLength(&p->links[1]);
}

void CarEntity_construct(CarEntity *self,CarEntitySettings *p)
{
    v4si offset;
    Entity_construct_base(self,D_00717078,0x430,&p->name,5);
    *(void **)self = CarEntity_vtable;
    CarInterface_construct((void ***)&self->car);
    self->trigger.vtable = (const TriggerPartMethods *)CarTrigger_vtable;
    self->trigger.on = false;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = 0;
    self->trigger.next = false;
    self->settings = *p;
    self->model = Scene_createModel(SceneManager_find(getSceneManager(),Octaword_fromText(D_00717080)),(Name *)&p->model,Identity(),0);
    f32 one = 1.0f;
    self->marker.model = self->model;
    u128 origin = pack(0.0f,0.0f,0.0f,one);
    self->marker.position = origin;
    self->marker.axis = pack(0.0f,0.0f,one,0.0f);
    Timer_set(&self->time,0.0f);
    Timer_set(&self->f208,1000.0f);
    Matrix_construct((Matrix *)self->world);
    Matrix_construct((Matrix *)self->drag);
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
    Matrix_construct((Matrix *)self->lastWorld);
    self->f3A0 = 0;
    InfTransmitter_construct((Track *)self->transmitter);
    InfTransmitter_setOwner((char *)self->transmitter,(s32)self);
    Name *monkey = (Name *)&self->settings.monkey;
    if (!hasNoMonkey(self)) {
        ((Track *)self->transmitter)->active = true;
        InfTransmitter_setMonkey((Track *)self->transmitter,monkey,1);
    }
    self->points[0] = self->points[1] = self->points[2] = self->points[3] = 0;
    *(Matrix *)self->lastWorld = Identity();
    self->ground = (v4sf &)self->f340 = vz;
    self->sway = 0.0f;
    /* matching device: an unused local keeps the retail stack slot of `angle`. */
    s32 spare[4];
    f32 angle;
    Timer_set(&angle,self->settings.startTime);
    self->pathTime = angle;
    Name *name = (Name *)&self->settings.animation;
    if (hasAnimation(self,Name())) Animator_setMotionByName(((Model *)self->model)->fFC,name);
    /* The original reads offset before it is set here: only the loop below sets it. */
    *(Marker *)&self->marker = Marker((Model *)self->model,origin,(u128)offset);
    self->pathId = MotionTable_find(getMotionTable(),(Name *)&p->path);
    if (self->pathId != -1) {
        void **item = (void **)::operator new(0x30);
        PathMotion_construct(item,*(Name *)&p->tripBehavior,*(Name *)&p->path,Name(),p->startTime);
        self->path = item;
        PathMotion_setSpeed(item,self->settings.speed);
    }
    ShapeFiles_applyTo(getShapeFiles(),(Name *)&p->model,(Model *)self->model);
    CollisionMeshes_attachTo((s32 *)getCollisionMeshes(),(Name *)&p->model,(Model *)self->model);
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
            CarEntityPoint_construct(node,&pos);
            self->points[i] = node;
        }
        link(self->points[0],self->points[1],self->points[2]);
        link(self->points[1],self->points[0],self->points[3]);
        link(self->points[2],self->points[0],self->points[3]);
        link(self->points[3],self->points[1],self->points[2]);
        Quad *quad = new Quad;
        CarEntitySurface_construct(quad,self->points[0],self->points[1],self->points[2],self->points[3]);
        self->surface = quad;
        self->points[0]->fixed = self->points[1]->fixed = true;
    }
}
