// BreakableEntity_construct: constructor of the 0xA80-byte actor object: copies the parameters, sets up the lists,
// names and matrices, creates the owned state machines, and loads the model and its handle.
#include "game/entity/BreakableEntity.h"
#include "name_compare.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Name {
    union { s128 q[2]; s64 d[4]; };
    Name() { q[0] = 0; q[1] = 0; }
    Name(s128 a, s128 b) { q[0] = a; q[1] = b; }
};

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Vec4 { s128 q; };
struct Matrix;
extern "C" void Matrix_construct(Matrix *);
struct Matrix {
    Vec4 r[4];
    Matrix() { Matrix_construct(this); }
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
extern "C" void deque_constructIterator_DamageRecord(void *);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
extern "C" void deque_initializeMap_DamageRecord(void *,u32);
struct Iter { s32 w[4]; };
/* matching device: the user-written copy constructor gives default allocator arguments their own stack slot. */
template <class T> struct Allocator { Allocator() {} Allocator(const Allocator &) {} };
struct Deque { s32 map,size; Iter start,finish;
    void init(const Allocator<s32> & = Allocator<s32>()) {
        map = 0; size = 0; deque_constructIterator_DamageRecord(&start); deque_constructIterator_DamageRecord(&finish); deque_initializeMap_DamageRecord(this,0); } };
struct Vector { s32 start,finish,limit;
    void init(const Allocator<f32> & = Allocator<f32>()) { start = 0; finish = 0; limit = 0; } };
extern "C" {
extern char D_00715F50[], D_00715F60[], D_00715F70[], D_00715F80[], D_00715F88[], D_00715F90[], D_00715FA0[], D_00715FB0[], D_00715FC0[];
extern void *BreakableEntity_vtable[], *BreakableTrigger_vtable[], *boss_ColorFlashBase_vtable[], *VLocalIdleState_vtable[], *Breakable_State_none_vtable[], *State_rotpanel_vtable[], *Breakable_CommandListener_vtable[];
extern s128 D_00715F20; /* "iArgBreak" */
extern Name D_00715F30;
extern void *stagePlaceholders;
extern s128 gameRandom;
void Entity_construct_base(void *,const char *,u32,void *,s32);
void InfTransmitter_construct(char *);
void EntityTransform_construct(Sub *);
void Matrix_construct(Matrix *);
void Timer_set(f32 *,f32);
void MessagePipe_construct(void *);
Name Octaword_fromText(const char *);
void * findDamageReceiver(const Name &);
void boss_HitHistory_construct(void *);
void EntitySwitches_construct(Item **,int);
void BreakableEntitySettings_doNothing(BreakableEntitySettings *);
Entity *getTrapSingle();
/* matching device: caller-side types; the definition uses its own names for the same registers. */
void ArgBreak_add(void *,BreakableEntitySettings *);
void InfTransmitter_setOwner(char *,int);
void EntityStateMachineHandle_construct(s32 **,s32);
void EntityState_construct_base(IdleState *,const Name &);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
void EntityOwnedEffectList_construct(s32 *);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
void EntityStateMachine_change(s32 **,IdleState *);
/* matching device: the call also passes a name by value; the definition ignores it. */
s32 PlaceholderTable_find(void *,Name);
Sub EntityTransform_constructFromName(Name,s32);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
const Matrix *EntityTransform_makeMatrix(Sub *);
void ***getSceneManager();
/* matching device: caller-side types; the definition uses its own names for the same registers. */
s32 SceneManager_find(void ***,const Name &);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
Model *Scene_createModel(s32,Name *,Matrix *,s32);
void **getShapeFiles();
/* matching device: caller-side types; the definition uses its own names for the same registers. */
s32 ShapeFiles_applyTo(void **,Name *,Model *);
void **getCollisionMeshes();
/* matching device: the call passes two more arguments than the definition reads. */
void CollisionMeshes_attachTo(s32 *,Name *,Model *);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
void Animator_setMotionByName(s32,Name *);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
s32 *getGameValues();
s32 getAreaValues();
/* matching device: caller-side types; the definition uses its own names for the same registers. */
s32 Variables_getNumber(void *,const Name *);
void ZoneTracker_setScene(void *,void *);
/* matching device: the name is passed by value, which is a hidden pointer in the definition. */
void TrapBlut_construct(s8 **,Name,s32);
void TrapBlut_setListener(void **,s32);
void luaParam_setNamespaceFromEntity(s32);
/* matching device: returns bool, so the byte stores do not alias other fields. */
bool luaParam_getFlag(const char *);
f32 luaParam_getNumber(const char *,f32);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
f32 Random_nextFloat(s128 *);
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
    deque_constructIterator_DamageRecord(&self->damages.start);
    deque_constructIterator_DamageRecord(&self->damages.finish);
    deque_initializeMap_DamageRecord(queue,0);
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
    return sameName(self->settings.part.lo, k.q[0]) && sameName(self->settings.part.hi, k.q[1]);
}
static inline bool isTarget(const BreakableEntity *self, const Name &k)
{
    return sameName(self->settings.target.lo, k.q[0]) && sameName(self->settings.target.hi, k.q[1]);
}
static inline bool isAnimation(const BreakableEntity *self, const Name &k)
{
    return sameNameAsm2(self->settings.animation.lo, k.q[0]) && sameNameAsm2(self->settings.animation.hi, k.q[1]);
}
static inline bool hasEvent(const BreakableEntity *self)
{
    bool empty = sameName(self->settings.event.lo, 0) && sameName(self->settings.event.hi, 0);
    return !empty;
}
static inline s32 **makeOwner(BreakableEntity *self)
{
    s32 **p = new s32 *;
    EntityStateMachineHandle_construct(p,(s32)self);
    return p;
}

void BreakableEntity_construct(BreakableEntity *const self,BreakableEntitySettings *p)
{
    Entity_construct_base(self,D_00715F50,0xA80,&p->name,5);
    *(void **)self = BreakableEntity_vtable;
    self->trigger.vtable = (const TriggerPartMethods *)BreakableTrigger_vtable;
    bool enabled = p->f24A;
    self->trigger.on = enabled;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = 0;
    self->trigger.next = enabled;
    InfTransmitter_construct((char *)self->transmitter);
    self->settings = *p;
    EntityTransform_construct((Sub *)&self->transform);
    EntityTransform_construct((Sub *)&self->local);
    self->partStates = 0;
    self->blinks = false;
    Matrix_construct((Matrix *)self->base);
    Timer_set(&self->time,0.0f);
    Matrix_construct((Matrix *)self->targetMatrix);
    self->hidden = false;
    MessagePipe_construct(self->messages);
    self->life = p->life;
    Timer_set(&self->blinkTime,0.0f);
    self->inView = true;
    self->viewRadius = 100.0f;
    initList(self);
    self->started = false;
    *(Matrix *)self->world = DefaultMatrix();
    self->reactions = findDamageReceiver(Octaword_fromText(D_00715F60));
    self->soundHolder = 0;
    initQueue(self);
    boss_HitHistory_construct(&self->hits);
    Timer_set(&self->swingTime,0.0f);
    self->swing = vz;
    self->event = 0;
    self->eventListener = 0;
    EntitySwitches_construct((Item **)&self->visibility,(s32)self);
    *(Matrix *)self->lastWorld = DefaultMatrix();
    self->shake.vtable = boss_ColorFlashBase_vtable;
    self->shake.offset = 0;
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
    BreakableEntitySettings_doNothing(&self->settings);
    Entity *mgr = getTrapSingle();
    ArgBreak_add(mgr->query(D_00715F20),&self->settings);
    self->animationTime = 0.0f;
    (Name &)self->animation = Name();
    InfTransmitter_setOwner((char *)self->transmitter,(s32)self);
    self->touchedByCar = false;
    *(Matrix *)self->base = Identity();
    self->touched = false;
    self->damaged = false;
    self->states = makeOwner(self);
    {
        IdleState *obj = new IdleState;
        EntityState_construct_base(obj,Octaword_fromText(D_00715F70));
        obj->vtable = VLocalIdleState_vtable;
        EntityOwnedEffectList_construct(&obj->code);
        Timer_set(&obj->f44,0.0f);
        Timer_set(&obj->f48,0.0f);
        obj->flag = false;
        EntityStateMachine_change(self->states,obj);
    }
    Ref *ref = (Ref *)PlaceholderTable_find(stagePlaceholders,(Name &)self->settings.place);
    s128 a = ref->a.q;
    /* matching device: hold the following loads back one step. */
    asm("" : "=r"(ref) : "0"(ref));
    s128 b = ref->b.q;
    self->homePosition = a;
    /* matching device: read the name argument only after the first axis is stored. */
    asm("" : "+m"(self->settings.place.lo), "+m"(self->settings.place.hi));
    s128 c = ref->c.q;
    self->homeRotation = b;
    self->homeScale = c;
    self->position = a;
    {
        Sub tmp = EntityTransform_constructFromName((Name &)self->settings.place,1);
        ((Sub &)self->transform).a = tmp.a;
        ((Sub &)self->transform).b = tmp.b;
        ((Sub &)self->transform).c = tmp.c;
        ((Sub &)self->transform).m.r[0] = tmp.m.r[0];
        ((Sub &)self->transform).m.r[1] = tmp.m.r[1];
        ((Sub &)self->transform).m.r[2] = tmp.m.r[2];
        ((Sub &)self->transform).m.r[3] = tmp.m.r[3];
    }
    Matrix m = *EntityTransform_makeMatrix((Sub *)&self->transform);
    self->model = Scene_createModel(SceneManager_find(getSceneManager(),Octaword_fromText(D_00715F80)),(Name *)&p->model,&m,0);
    ShapeFiles_applyTo(getShapeFiles(),(Name *)&p->model,(Model *)self->model);
    CollisionMeshes_attachTo((s32 *)getCollisionMeshes(),(Name *)&p->model,(Model *)self->model);
    if (!isAnimation(self,Name())) {
        Name n = (Name &)self->settings.animation;
        Animator_setMotionByName(((Model *)self->model)->id,&n);
        (Name &)self->animation = n;
    }
    self->partStates = makeOwner(self);
    if (isPart(self,Name()) || isPart(self,Octaword_fromText(D_00715F88))) {
        IdleState *obj = (IdleState *)::operator new(0x40);
        EntityState_construct_base(obj,Octaword_fromText(D_00715F88));
        obj->vtable = Breakable_State_none_vtable;
        EntityStateMachine_change(self->partStates,obj);
    } else if (isPart(self,Octaword_fromText(D_00715FC0))) {
        IdleState *obj = new IdleState;
        EntityState_construct_base(obj,Octaword_fromText(D_00715FC0));
        obj->vtable = State_rotpanel_vtable;
        obj->code = 2;
        f32 angle = Random_nextFloat(&gameRandom);
        obj->f44 = (angle+angle)*3.141592741f;
        EntityStateMachine_change(self->partStates,obj);
    }
    if (self->settings.f249 && (u8)Variables_getNumber(getGameValues(),(Name *)&self->settings.name)) self->blinks = true;
    if (self->settings.f248 && (u8)Variables_getNumber((void *)getAreaValues(),(Name *)&self->settings.name)) self->blinks = true;
    if (!isTarget(self,Name())) {
        Sub tmp = EntityTransform_constructFromName((Name &)self->settings.target,1);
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
        ZoneTracker_setScene(self->region,(void *)SceneManager_find(getSceneManager(),key));
    }
    self->regionState = 2;
    f32 value;
    Timer_set(&value,10.0f);
    self->swingTime = value;
    if (hasEvent(self)) {
        s8 **event = new s8 *;
        TrapBlut_construct(event,(Name &)self->settings.event,0);
        self->event = event;
        Listener *l = new Listener;
        l->vt = Breakable_CommandListener_vtable;
        l->self = self;
        (Listener *&)self->eventListener = l;
        TrapBlut_setListener((void **)self->event,(s32)l);
    }
    luaParam_setNamespaceFromEntity((s32)self);
    self->alwaysActive = luaParam_getFlag(D_00715F90);
    self->regionOnly = luaParam_getFlag(D_00715FA0);
    self->sensorLength = luaParam_getNumber(D_00715FB0,500.0f);
}
