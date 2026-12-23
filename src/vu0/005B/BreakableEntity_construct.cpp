// BreakableEntity_construct: constructor of the 0xA80-byte actor object: copies the parameters, sets up the lists,
// names and matrices, creates the owned state machines, and loads the model and its handle.
#include "game/entity/BreakableEntity.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Name {
    union { s128 q[2]; s64 d[4]; };
    Name() { q[0] = 0; q[1] = 0; }
    Name(s128 a, s128 b) { q[0] = a; q[1] = b; }
};

static inline bool Eq128(s128 a, s128 b)
{
    typedef short v8hi __attribute__((vector_size(16)));
    v4si same = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi packed = __builtin_mips5900_ppach((v8hi)(s128)0, (v8hi)same);
    s128 full = (s128)packed;
    u64 low = ~(u64)full;
    s32 r;
    /* matching device: 64-bit test for zero without the truncation the compiler adds. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(low));
    return r;
}

/* matching device: the same comparison as one scheduling unit; used for n80 only. */
static inline bool Eq128b(s128 a, s128 b)
{
    typedef short v8hi __attribute__((vector_size(16)));
    v4si same = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi packed = __builtin_mips5900_ppach((v8hi)(s128)0, (v8hi)same);
    s128 full = (s128)packed;
    u64 low = (u64)full;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(low));
    return r;
}

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Vec4 { s128 q; };
struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    Vec4 r[4];
    Matrix() { func_00441F40(this); }
};

struct Sub {
    Vec4 a,b,c;
    Matrix m;
};
struct Model { u8 pad[0xFC]; s32 id; };
struct Ref { u8 pad[0x20]; Vec4 a,b,c; };
struct Handle { s32 id; void *data; };
struct Item;
struct IdleState {
    const void *vtable;
    u8 pad[0x3C];
    s32 code;
    f32 f44, f48;
    bool flag;
};
struct Listener { void *vt; BreakableEntity *self; };
extern "C" void func_005BF998(void *);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
extern "C" void func_005BF9AC(void *,u32);
struct Iter { s32 w[4]; };
/* matching device: the user-written copy constructor gives default allocator arguments their own stack slot. */
template <class T> struct Allocator { Allocator() {} Allocator(const Allocator &) {} };
struct Deque { s32 map,size; Iter start,finish;
    void init(const Allocator<s32> & = Allocator<s32>()) {
        map = 0; size = 0; func_005BF998(&start); func_005BF998(&finish); func_005BF9AC(this,0); } };
struct Vector { s32 start,finish,limit;
    void init(const Allocator<f32> & = Allocator<f32>()) { start = 0; finish = 0; limit = 0; } };
extern "C" {
extern char D_00715F50[], D_00715F60[], D_00715F70[], D_00715F80[], D_00715F88[], D_00715F90[], D_00715FA0[], D_00715FB0[], D_00715FC0[];
extern void *BreakableEntity_vtable[], *D_006B44F0[], *D_006A3298[], *VLocalIdleState_vtable[], *State_none_006B44B8_vtable[], *State_rotpanel_vtable[], *D_006B4438[];
extern s128 D_00715F20;
extern Name D_00715F30;
extern void *D_00649D60;
extern s128 D_00698E48;
void Entity_construct_base(void *,const char *,u32,void *,s32);
void func_00377FA4(char *);
void func_00379864(Sub *);
void func_00441F40(Matrix *);
void Timer_set(f32 *,f32);
void func_0037D5C0(void *);
Name Octaword_fromText(const char *);
void * func_00208F2C(const Name &);
void func_004432CC(void *);
void func_00381CCC(Item **,int);
void func_00371EC0(BreakableEntitySettings *);
Entity *func_0037D348();
/* matching device: caller-side types; the definition uses its own names for the same registers. */
void func_0037C8B4(void *,BreakableEntitySettings *);
void func_00377EF0(char *,int);
void func_00378AEC(s32 **,s32);
void EntityState_construct_base(IdleState *,const Name &);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
void func_00378C50(s32 *);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
void EntityStateMachine_change(s32 **,IdleState *);
/* matching device: the call also passes a name by value; the definition ignores it. */
s32 func_0027240C(void *,Name);
Sub func_00379B9C(Name,s32);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
const Matrix *func_0037A1CC(Sub *);
void ***func_00281870();
/* matching device: caller-side types; the definition uses its own names for the same registers. */
s32 func_0028197C(void ***,const Name &);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
Model *func_0027F8CC(s32,Name *,Matrix *,s32);
void **func_0023F4A0();
/* matching device: caller-side types; the definition uses its own names for the same registers. */
s32 func_0023F6C4(void **,Name *,Model *);
void **func_002410F8();
/* matching device: the call passes two more arguments than the definition reads. */
void func_00241200(s32 *,Name *,Model *);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
void func_0023C3D8(s32,Name *);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
s32 *func_002716BC();
s32 func_00271764();
/* matching device: caller-side types; the definition uses its own names for the same registers. */
s32 func_003713F8(void *,const Name *);
void func_002799B8(void *,void *);
/* matching device: the name is passed by value, which is a hidden pointer in the definition. */
void func_0038424C(s8 **,Name,s32);
void func_00383E00(void **,s32);
void func_0037C384(s32);
/* matching device: returns bool, so the byte stores do not alias other fields. */
bool func_0037BBAC(const char *);
f32 func_0037B960(const char *,f32);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
f32 func_0036F4D4(s128 *);
void BreakableEntity_construct(BreakableEntity *,BreakableEntitySettings *);
}

static inline void initList(BreakableEntity *const self, const Allocator<f32> & = Allocator<f32>())
{
    self->particles = 0;
    self->particlesEnd = 0;
    self->particlesLimit = 0;
}
static inline void initQueue(BreakableEntity *const self, const Allocator<s32> & = Allocator<s32>())
{
    BreakableEntityDeque *const queue = &self->damages;
    self->damages.map = 0;
    self->damages.size = 0;
    func_005BF998(&self->damages.start);
    func_005BF998(&self->damages.finish);
    func_005BF9AC(queue,0);
}
/* matching device: each row is stored as soon as it is computed, with the vector types that keep the row order. */
static inline Matrix DefaultMatrix()
{
    Matrix m;
    s128 z = (s128)0;
    v2di r3 = (v2di)__builtin_mips5900_pcpyud((v2di)z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    m.r[3].q = (s128)r3;
    s128 r1 = (s128)__builtin_mips5900_pcpyud((v2di)r3, (v2di)z);
    m.r[1].q = (s128)r1;
    v4si r0 = (v4si)__builtin_mips5900_prot3w((v4si)r1);
    m.r[0].q = (s128)r0;
    v4si r2 = (v4si)__builtin_mips5900_prot3w((v4si)r0);
    m.r[2].q = (s128)r2;
    return m;
}
/* matching device: the same row order as above; the copy on return gives the caller its own temporary. */
static inline Matrix Identity()
{
    Matrix m;
    s128 z = (s128)0;
    v2di r3 = (v2di)__builtin_mips5900_pcpyud((v2di)z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    m.r[3].q = (s128)r3;
    s128 r1 = (s128)__builtin_mips5900_pcpyud((v2di)r3, (v2di)z);
    m.r[1].q = (s128)r1;
    v4si r0 = (v4si)__builtin_mips5900_prot3w((v4si)r1);
    m.r[0].q = (s128)r0;
    v4si r2 = (v4si)__builtin_mips5900_prot3w((v4si)r0);
    m.r[2].q = (s128)r2;
    return Matrix(m);
}
/* matching device: rows are stored in the order they are computed, with the position row first. */
static inline Matrix Translate(Vec4 p)
{
    Matrix m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)p.q, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    s128 z = 0;
    v2di r3 = __builtin_mips5900_pcpyud((v2di)z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    m.r[3].q = (s128)w;
    s128 r1 = (s128)__builtin_mips5900_pcpyud(r3, (v2di)z);
    m.r[1].q = (s128)r1;
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    m.r[0].q = (s128)r0;
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.r[2].q = (s128)r2;
    return Matrix(m);
}
static inline bool isPart(const BreakableEntity *self, const Name &k)
{
    return Eq128(self->settings.part.lo,k.q[0]) && Eq128(self->settings.part.hi,k.q[1]);
}
static inline bool isTarget(const BreakableEntity *self, const Name &k)
{
    return Eq128(self->settings.target.lo,k.q[0]) && Eq128(self->settings.target.hi,k.q[1]);
}
static inline bool isAnimation(const BreakableEntity *self, const Name &k)
{
    return Eq128b(self->settings.animation.lo,k.q[0]) && Eq128b(self->settings.animation.hi,k.q[1]);
}
static inline bool hasEvent(const BreakableEntity *self)
{
    bool empty = Eq128(self->settings.event.lo,(s128)0) && Eq128(self->settings.event.hi,(s128)0);
    return !empty;
}
static inline s32 **makeOwner(BreakableEntity *self)
{
    s32 **p = new s32 *;
    func_00378AEC(p,(s32)self);
    return p;
}

void BreakableEntity_construct(BreakableEntity *const self,BreakableEntitySettings *p)
{
    Entity_construct_base(self,D_00715F50,0xA80,&p->name,5);
    *(void **)self = BreakableEntity_vtable;
    self->trigger.vtable = D_006B44F0;
    bool enabled = p->f24A;
    self->trigger.on = enabled;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.time = 0;
    self->trigger.next = enabled;
    func_00377FA4((char *)self->transmitter);
    self->settings = *p;
    func_00379864((Sub *)&self->transform);
    func_00379864((Sub *)&self->local);
    self->partStates = 0;
    self->blinks = false;
    func_00441F40((Matrix *)self->base);
    Timer_set(&self->time,0.0f);
    func_00441F40((Matrix *)self->targetMatrix);
    self->hidden = false;
    func_0037D5C0(self->messages);
    self->life = p->life;
    Timer_set(&self->blinkTime,0.0f);
    self->inView = true;
    self->viewRadius = 100.0f;
    initList(self);
    self->started = false;
    *(Matrix *)self->world = DefaultMatrix();
    self->reactions = func_00208F2C(Octaword_fromText(D_00715F60));
    self->soundHolder = 0;
    initQueue(self);
    func_004432CC(&self->hits);
    Timer_set(&self->swingTime,0.0f);
    self->swing = vz;
    self->event = 0;
    self->eventListener = 0;
    func_00381CCC((Item **)&self->visibility,(s32)self);
    *(Matrix *)self->lastWorld = DefaultMatrix();
    self->shake.vtable = D_006A3298;
    (s128 &)self->shake.offset = 0;
    self->shake.active = 0;
    self->shake.f24 = 1;
    self->shake.f28 = 1.0f;
    self->shake.f2C = 1.0f;
    self->shake.f30 = 0;
    self->shake.f34 = 0;
    self->hitByOther = false;
    self->fA74 = 0;
    self->alwaysActive = false;
    self->regionOnly = false;
    func_00371EC0(&self->settings);
    Entity *mgr = func_0037D348();
    func_0037C8B4(mgr->query(D_00715F20),&self->settings);
    self->animationTime = 0.0f;
    (Name &)self->animation = Name();
    func_00377EF0((char *)self->transmitter,(s32)self);
    self->touchedByCar = false;
    *(Matrix *)self->base = Identity();
    self->touched = false;
    self->damaged = false;
    self->states = makeOwner(self);
    {
        IdleState *obj = new IdleState;
        EntityState_construct_base(obj,Octaword_fromText(D_00715F70));
        obj->vtable = VLocalIdleState_vtable;
        func_00378C50(&obj->code);
        Timer_set(&obj->f44,0.0f);
        Timer_set(&obj->f48,0.0f);
        obj->flag = false;
        EntityStateMachine_change(self->states,obj);
    }
    Ref *ref = (Ref *)func_0027240C(D_00649D60,(Name &)self->settings.place);
    s128 a = ref->a.q;
    /* matching device: hold the following loads back one step. */
    asm("" : "=r"(ref) : "0"(ref));
    s128 b = ref->b.q;
    (s128 &)self->homePosition = a;
    /* matching device: read the name argument only after the first axis is stored. */
    asm("" : "+m"(self->settings.place.lo), "+m"(self->settings.place.hi));
    s128 c = ref->c.q;
    (s128 &)self->homeRotation = b;
    (s128 &)self->homeScale = c;
    (s128 &)self->position = a;
    {
        Sub tmp = func_00379B9C((Name &)self->settings.place,1);
        ((Sub &)self->transform).a = tmp.a;
        ((Sub &)self->transform).b = tmp.b;
        ((Sub &)self->transform).c = tmp.c;
        ((Sub &)self->transform).m.r[0] = tmp.m.r[0];
        ((Sub &)self->transform).m.r[1] = tmp.m.r[1];
        ((Sub &)self->transform).m.r[2] = tmp.m.r[2];
        ((Sub &)self->transform).m.r[3] = tmp.m.r[3];
    }
    Matrix m = *func_0037A1CC((Sub *)&self->transform);
    self->model = func_0027F8CC(func_0028197C(func_00281870(),Octaword_fromText(D_00715F80)),(Name *)&p->model,&m,0);
    func_0023F6C4(func_0023F4A0(),(Name *)&p->model,(Model *)self->model);
    func_00241200((s32 *)func_002410F8(),(Name *)&p->model,(Model *)self->model);
    if (!isAnimation(self,Name())) {
        Name n = (Name &)self->settings.animation;
        func_0023C3D8(((Model *)self->model)->id,&n);
        (Name &)self->animation = n;
    }
    self->partStates = makeOwner(self);
    if (isPart(self,Name()) || isPart(self,Octaword_fromText(D_00715F88))) {
        IdleState *obj = (IdleState *)::operator new(0x40);
        EntityState_construct_base(obj,Octaword_fromText(D_00715F88));
        obj->vtable = State_none_006B44B8_vtable;
        EntityStateMachine_change(self->partStates,obj);
    } else if (isPart(self,Octaword_fromText(D_00715FC0))) {
        IdleState *obj = new IdleState;
        EntityState_construct_base(obj,Octaword_fromText(D_00715FC0));
        obj->vtable = State_rotpanel_vtable;
        obj->code = 2;
        f32 angle = func_0036F4D4(&D_00698E48);
        obj->f44 = (angle+angle)*3.141592741f;
        EntityStateMachine_change(self->partStates,obj);
    }
    if (self->settings.f249 && (u8)func_003713F8(func_002716BC(),(Name *)&self->settings.name)) self->blinks = true;
    if (self->settings.f248 && (u8)func_003713F8((void *)func_00271764(),(Name *)&self->settings.name)) self->blinks = true;
    if (!isTarget(self,Name())) {
        Sub tmp = func_00379B9C((Name &)self->settings.target,1);
        (Vec4 &)self->targetMatrix[0] = tmp.m.r[0];
        (Vec4 &)self->targetMatrix[1] = tmp.m.r[1];
        (Vec4 &)self->targetMatrix[2] = tmp.m.r[2];
        (Vec4 &)self->targetMatrix[3] = tmp.m.r[3];
    } else {
        *(Matrix *)self->targetMatrix = Translate((Vec4 &)self->transform.position);
    }
    Handle *h = new Handle;
    h->id = -1;
    h->data = 0;
    self->region = h;
    {
        /* matching device: read the key through a pointer so both halves share one base address. */
        const s128 *src = D_00715F30.q;
        Name key(src[0],src[1]);
        func_002799B8(self->region,(void *)func_0028197C(func_00281870(),key));
    }
    self->regionState = 2;
    f32 value;
    Timer_set(&value,10.0f);
    self->swingTime = value;
    if (hasEvent(self)) {
        s8 **event = new s8 *;
        func_0038424C(event,(Name &)self->settings.event,0);
        self->event = event;
        Listener *l = new Listener;
        l->vt = D_006B4438;
        l->self = self;
        (Listener *&)self->eventListener = l;
        func_00383E00((void **)self->event,(s32)l);
    }
    func_0037C384((s32)self);
    self->alwaysActive = func_0037BBAC(D_00715F90);
    self->regionOnly = func_0037BBAC(D_00715FA0);
    self->sensorLength = func_0037B960(D_00715FB0,500.0f);
}
