/* Constructor of a configurable actor: copies its settings, loads the model, and builds the state machine
   named by the settings. Layouts are inferred from the copies, allocation sizes and calls. */
#include "game/entity/RangeSwitchEntity.h"
#include "name_compare.h"
#include "game/entity/parts.h"

inline void *operator new(unsigned, void *p) { return p; }

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: the VU constant has xyz zero and w one. */
register v4sf vz asm("vf0");

struct Name;
struct Matrix;
struct Entry;
struct Machine;
struct StateBase;
/* matching device: these prototypes name the structures of this file. Some definitions elsewhere use plain words
   for the same arguments and results. */
extern "C" {
void Matrix_construct(Matrix *);
void Octaword_fromText(Name *, const char *);
void EntityTransform_construct(Entry *);
void Timer_set(f32 *, f32);
void EntityStateMachineHandle_construct(Machine *, void *);
void EntityState_construct_base(StateBase *, const Name &);
void EntityStateMachine_change(Machine *, StateBase *);
}

struct Key { union { u128 q[2]; char text[32]; }; };
struct Name : Key {
    Name() { q[0] = 0; q[1] = 0; }
    Name(const char *text) { Octaword_fromText(this, text); }
    Name(const Key &n) { q[0] = n.q[0]; q[1] = n.q[1]; }
};

static inline s32 equalPlain(u128 a, u128 b)
{
    u64 flag = nameDifference(a, b) == 0;
    s32 same;
    /* matching device: the compiler's own compare, kept apart from the branch by an empty barrier. This gives
       the compare one more step in the schedule than the instruction above. */
    __asm__("" : "=r"(same) : "0"(flag));
    return same;
}

struct Vec4 { u128 q; };
struct Matrix {
    Vec4 r[4];
    Matrix() { Matrix_construct(this); }
};
struct Entry {
    Vec4 pos, turn, scale, rest[4];
    Entry() { EntityTransform_construct(this); }
};
struct Timer {
    f32 value;
    Timer(f32 v) { Timer_set(&value, v); }
};

static inline Matrix Identity() __attribute__((always_inline));
static inline Matrix Identity()
{
    Matrix m;
    u128 z = 0;
    u128 r3 = (u128)__builtin_mips5900_pcpyud((v2di)z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((v2di)r3, (v2di)z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.r[3].q = r3;
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    return Matrix(m);
}
static inline Matrix Translate(u128 t)
{
    Matrix m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    u128 z = 0;
    u128 r3 = (u128)__builtin_mips5900_pcpyud((v2di)z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((v2di)r3, (v2di)z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.r[3].q = (u128)w;
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    return Matrix(m);
}
static inline u128 Pair(f32 lo, f32 hi)
{
    u128 r;
    /* matching device: pack two float words. */
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}
static inline u128 Splat(f32 v)
{
    u128 xy = Pair(v, v), zw = Pair(v, v);
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Model;
struct Skeleton;
/* matching device: these prototypes name the structures of this file. Some definitions elsewhere use plain words
   for the same arguments and results. */
extern "C" {
extern const char D_0071B040[], D_0071B050[], D_0071B060[], D_0071B078[], D_0071B080[], D_0071B088[], D_0071B098[],
    D_0071B0A8[], D_0071B0B8[], D_0071B0C8[], D_0071B0E0[], D_0071B0F0[], D_0071B100[], D_0071B110[], D_0071B120[],
    D_0071B130[], D_0071B140[], D_0071B148[], D_0071B158[], D_0071B160[], D_0071B168[], D_0071B170[], D_0071B180[],
    D_0071B190[], D_0071B198[], D_0071B1A8[], D_0071B1C0[], D_0071B1D0[], D_0071B1D8[], D_0071B1E8[];
extern const char RangeSwitchEntity_vtable[], RangeSwitchTrigger_vtable[], RangeSwitch_VWaitingForTouchState_vtable[], RangeSwitch_State_none_vtable[], State_dashzone_vtable[], State_jumpzone_vtable[], State_energycharger_vtable[],
    State_watching_trigger_vtable[], State_turnfloor_vtable[], State_dependdoor_vtable[], State_multitrigger_vtable[], State_ortrigger_vtable[], State_rollertrans_vtable[], State_rolleranim_vtable[], State_expand_vtable[],
    State_debug_vtable[], State_eaves_vtable[], Eaves_State_out_vtable[], State_eaves_single_vtable[], State_waitfortouch_vtable[], State_majin_jar_vtable[], State_waiting_for_inrange_vtable[], State_majin_stage_vtable[],
    State_stg_sts_vtable[], State_scene_particle_vtable[];
extern u128 D_0071B030; /* "iDashBallHolder" */
void Entity_construct_base(void *, const char *, s32, const Key *, s32);
void MessagePipe_construct(void *);
void EvInterface_construct(void *);
void EntitySwitches_construct(void *, RangeSwitchEntity *);
void luaParam_setNamespaceFromEntity(RangeSwitchEntity *);
f32 luaParam_getNumber(const char *, f32);
Entry EntityTransform_constructFromName(Key, s32);
void *getSceneManager();
void *SceneManager_find(void *, const Name &);
Model *Scene_createModel(void *, const Key *, const Matrix *, bool);
const Matrix *EntityTransform_makeMatrix(const Entry *);
void Model_setMatrix(Model *, const Matrix *);
void *getShapeFiles();
void ShapeFiles_applyTo(void *, const Key *, Model *);
void *getCollisionMeshes();
void CollisionMeshes_attachTo(void *, const Key *, Model *);
void Animator_setMotionByName(Skeleton *, const Key *);
f32 Animator_getLength(Skeleton *, s32);
void MotionEventSlots_reserveEffects(s32 *, s32);
void State_enemyspawn_construct(void *);
void State_kite_construct(void *);
void State_dash_ball_construct(void *, RangeSwitchEntity *);
void Seesaw_construct(void *);
Entity *getTrapSingle();
void DashBallHolder_add(void *, RangeSwitchEntity *);
void TrapShadow_construct(void *, const Key &);
void *getStageValues();
void *getGameValues();
s32 Variables_getNumber(void *, const Key *);
}

#define NEW(T) new (::operator new(sizeof(T))) T

/* A machine holds states by name. Each state starts with its table and name. */
struct Machine {
    void *head;
    Machine(void *owner) { EntityStateMachineHandle_construct(this, owner); }
    void add(StateBase *s) { EntityStateMachine_change(this, s); }
};
/* The part that all states begin with. */
struct StateBase {
    const void *vt;
    u8 pad[0x3C];
    StateBase(const Name &name) { EntityState_construct_base(this, name); }
};

struct Skeleton;
struct Model { u8 pad[0x30]; u8 b30, b31, b32; u8 pad33[0xC9]; Skeleton *skeleton; };
static inline bool isPlace(const RangeSwitchEntity *self, const Name &n)
{
    return equalPlain(self->settings.place.lo, n.q[0]) && equalPlain(self->settings.place.hi, n.q[1]);
}
static inline bool isBone(const RangeSwitchEntity *self, const Name &n)
{
    return sameName(self->settings.otherPlace.lo, n.q[0]) && sameName(self->settings.otherPlace.hi, n.q[1]);
}
static inline bool isModel(const RangeSwitchEntity *self, const Name &n)
{
    return sameName(self->settings.model.lo, n.q[0]) && sameName(self->settings.model.hi, n.q[1]);
}
static inline bool isClip(const RangeSwitchEntity *self, const Name &n)
{
    return sameName(self->settings.animation.lo, n.q[0]) && sameName(self->settings.animation.hi, n.q[1]);
}
static inline bool isState(const RangeSwitchEntity *self, const Name &n)
{
    return sameName(self->settings.state.lo, n.q[0]) && sameName(self->settings.state.hi, n.q[1]);
}
static inline bool noShapes(const RangeSwitchEntity *self)
{
    return emptyName(self->settings.shapes.lo) && emptyName(self->settings.shapes.hi);
}
struct Table { void *pad[2]; void *(*find)(void *, u128); };

/* The states. Their constructors are inlined into the factory below. */
#define PLAIN_STATE(type, table) \
    struct type : StateBase { type(const Name &name) : StateBase(name) { vt = table; } }
PLAIN_STATE(Idle, RangeSwitch_State_none_vtable);
PLAIN_STATE(StateB098, State_dashzone_vtable);
PLAIN_STATE(StateB0A8, State_jumpzone_vtable);
PLAIN_STATE(StateB0C8, State_watching_trigger_vtable);
PLAIN_STATE(StateB100, State_multitrigger_vtable);
PLAIN_STATE(StateB110, State_ortrigger_vtable);

struct ModelState : StateBase {
    s32 count; u8 pad44[0xC];
    ModelState(const Name &name) : StateBase(name) { vt = RangeSwitch_VWaitingForTouchState_vtable; count = 0; }
};
struct StateB0B8 : StateBase {
    Machine *machine, *w44, *w48; f32 timer; u8 pad50[0x10];
    StateB0B8(const Name &name) : StateBase(name)
    {
        vt = State_energycharger_vtable;
        w44 = 0;
        w48 = 0;
        Timer_set(&timer, 0.0f);
        machine = NEW(Machine)(this);
        {
            StateBase *s = NEW(StateB0C8)(Name(D_0071B0C8));
            EntityStateMachine_change(machine, s);
        }
    }
};
struct StateB0E0 : StateBase {
    f32 f40; u8 pad44[0xC];
    StateB0E0(const Name &name) : StateBase(name) { vt = State_turnfloor_vtable; f40 = 1.5707964f; }
};
struct StateB0F0 : StateBase {
    bool b40; s32 w44; s32 w48; s32 w4C;
    StateB0F0(const Name &name) : StateBase(name) { vt = State_dependdoor_vtable; b40 = false; w44 = 0; w48 = 0; }
};
struct StateB120 : StateBase { u8 pad40[0x10]; StateB120(const Name &name) : StateBase(name) { vt = State_rollertrans_vtable; } };
struct StateB130 : StateBase { u8 pad40[0x10]; StateB130(const Name &name) : StateBase(name) { vt = State_rolleranim_vtable; } };
struct StateB140 : StateBase {
    f32 timer; u8 pad44[0xC];
    StateB140(const Name &name) : StateBase(name) { vt = State_expand_vtable; Timer_set(&timer, 0.0f); }
};
struct StateB158 : StateBase {
    Machine *w40; f32 timer; u8 pad48[0x28]; Machine *w70; u8 pad74[0xC];
    StateB158(const Name &name) : StateBase(name) { vt = State_debug_vtable; w40 = 0; Timer_set(&timer, 0.0f); w70 = 0; }
};
struct StateB168 : StateBase {
    f32 timer; u8 pad44[0xC];
    StateB168(const Name &name) : StateBase(name) { vt = Eaves_State_out_vtable; Timer_set(&timer, 0.0f); }
};
struct StateB160 : StateBase {
    f32 time, limit; Machine *machine; u8 pad4C[4];
    StateB160(const Name &name) : StateBase(name)
    {
        vt = State_eaves_vtable;
        Timer_set(&time, 0.0f);
        Timer_set(&limit, 0.0f);
        machine = NEW(Machine)(this);
        {
            StateBase *s = NEW(StateB168)(Name(D_0071B168));
            EntityStateMachine_change(machine, s);
        }
        limit = Timer(100.0f).value;
    }
};
struct StateB180 : StateBase {
    f32 timer; u8 pad44[0xC];
    StateB180(const Name &name) : StateBase(name) { vt = State_waitfortouch_vtable; Timer_set(&timer, 0.0f); }
};
struct StateB170 : StateBase {
    f32 time, limit; Machine *machine; u8 pad4C[4];
    StateB170(const Name &name) : StateBase(name)
    {
        vt = State_eaves_single_vtable;
        Timer_set(&time, 0.0f);
        Timer_set(&limit, 0.0f);
        machine = NEW(Machine)(this);
        {
            StateBase *s = NEW(StateB180)(Name(D_0071B180));
            EntityStateMachine_change(machine, s);
        }
        limit = Timer(100.0f).value;
    }
};
struct StateB1A8 : StateBase {
    bool b40; f32 timer; u8 pad48[8];
    StateB1A8(const Name &name) : StateBase(name) { vt = State_waiting_for_inrange_vtable; Timer_set(&timer, 0.0f); b40 = false; }
};
struct StateB198 : StateBase {
    Machine *machine; u8 pad44[0xC];
    StateB198(const Name &name) : StateBase(name)
    {
        vt = State_majin_jar_vtable;
        machine = NEW(Machine)(this);
        {
            StateBase *s = NEW(StateB1A8)(Name(D_0071B1A8));
            EntityStateMachine_change(machine, s);
        }
    }
};
struct StateB1D0 : StateBase {
    bool b40; s32 w44; u8 pad48[8];
    StateB1D0(const Name &name) : StateBase(name) { vt = State_stg_sts_vtable; b40 = false; w44 = 0; }
};
struct StateB1C0 : StateBase {
    Machine *machine, *w44; u8 pad48[8];
    StateB1C0(const Name &name) : StateBase(name)
    {
        vt = State_majin_stage_vtable;
        w44 = 0;
        machine = NEW(Machine)(this);
        {
            StateBase *s = NEW(StateB1D0)(Name(D_0071B1D0));
            EntityStateMachine_change(machine, s);
        }
    }
};
struct StateB1D8 : StateBase {
    s32 w40; s32 w44; bool b48; u8 pad4C[4];
    StateB1D8(const Name &name) : StateBase(name) { vt = State_scene_particle_vtable; w44 = 0; w40 = 0; b48 = true; }
};
/* These four have constructors of their own elsewhere. */
struct StateB148 { u8 data[0x130]; StateB148() { State_enemyspawn_construct(this); } };
struct StateB190 { u8 data[0x80]; StateB190() { State_kite_construct(this); } };
struct StateB1E8 { u8 data[0x70]; StateB1E8(RangeSwitchEntity *owner) { State_dash_ball_construct(this, owner); } };
struct ExtraState { u8 data[0x1A0]; ExtraState() { Seesaw_construct(this); } };
struct Effect { u8 data[0x30]; Effect(const Key &name) { TrapShadow_construct(this, name); } };

static inline f32 Same(f32 v) { return v; }

/* matching device: each function names its target itself, so that the address is not kept in a register. */
static inline void setLocalIdentity(RangeSwitchEntity *self) __attribute__((always_inline));
static inline void setLocalIdentity(RangeSwitchEntity *self)
{
    Matrix m;
    u128 z = 0;
    u128 r3 = (u128)__builtin_mips5900_pcpyud((v2di)z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((v2di)r3, (v2di)z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.r[3].q = r3;
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    *(Matrix *)self->local = m;
}

static inline void setModelMatrixIdentity(RangeSwitchEntity *self) __attribute__((always_inline));
static inline void setModelMatrixIdentity(RangeSwitchEntity *self)
{
    Matrix m;
    u128 z = 0;
    u128 r3 = (u128)__builtin_mips5900_pcpyud((v2di)z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((v2di)r3, (v2di)z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.r[3].q = r3;
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    *(Matrix *)self->modelMatrix = m;
}

/* The members in their order. */
static inline void initialize(RangeSwitchEntity *self, const RangeSwitchEntitySettings *p) __attribute__((always_inline));
static inline void initialize(RangeSwitchEntity *self, const RangeSwitchEntitySettings *p)
{
    Entity_construct_base(self, D_0071B040, sizeof(RangeSwitchEntity), (const Key *)&p->name, 5);
    *(const void **)self = RangeSwitchEntity_vtable;
    self->settings = *p;
    self->trigger.vtable = (const TriggerPartMethods *)RangeSwitchTrigger_vtable;
    self->trigger.on = false;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = Same(0.0f);
    self->trigger.next = false;
    self->trigger.fixed = false;
    self->animationSpeed = 1.0f;
    self->touched = false;
    self->model = 0;
    Timer_set(&self->time, 0.0f);
    EntityTransform_construct((Entry *)&self->transform);
    setLocalIdentity(self);
    self->animationLength = 0.0f;
    Matrix_construct((Matrix *)self->change);
    Matrix_construct((Matrix *)self->world);
    EntityTransform_construct((Entry *)&self->start);
    self->f810 = 0;
    setModelMatrixIdentity(self);
    self->touches = 0;
    MessagePipe_construct(self->messages);
    self->generator = 0;
    self->motionEvents[0] = 0;
    self->motionEvents[1] = 0;
    self->motionEvents[2] = 0;
    self->motionEvents[3] = 0;
    self->f880 = false;
    self->frames = 0;
    new (&self->f890) Name;
    self->updates = 0;
    EvInterface_construct(self->events);
    self->shapes = 0;
    self->soundHolder = 0;
    self->snap = 0;
    EntitySwitches_construct(&self->activity, self);
}

extern "C" void RangeSwitchEntity_construct(RangeSwitchEntity *self, const RangeSwitchEntitySettings *p)
{
    initialize(self, p);
    luaParam_setNamespaceFromEntity(self);
    self->animationSpeed = luaParam_getNumber(D_0071B050, self->animationSpeed);
    {
        Matrix none = Identity();
        *(Matrix *)self->change = none;
        *(Matrix *)self->world = none;
    }
    if (!(isPlace(self, Name()))) {
        (Entry &)self->transform = EntityTransform_constructFromName((const Key &)self->settings.place, 0);
    } else if (!(isBone(self, Name()))) {
        (Entry &)self->transform = EntityTransform_constructFromName((const Key &)self->settings.otherPlace, 1);
    } else {
        ((Entry &)self->transform).pos.q = (u128)vz;
        ((Vec4 &)self->boxSize).q = Splat(0.0f);
    }
    *(Matrix *)self->world = Translate(((Entry &)self->transform).pos.q);
    (Vec4 &)self->position = ((Entry &)self->transform).pos;
    (Vec4 &)self->boxPosition = ((Entry &)self->transform).pos;
    (Vec4 &)self->boxRotation = ((Entry &)self->transform).turn;
    (Vec4 &)self->boxSize = ((Entry &)self->transform).scale;
    *(Machine **)&self->touchStates = NEW(Machine)(self);
    {
            StateBase *s = NEW(ModelState)(Name(D_0071B060));
            EntityStateMachine_change(*(Machine **)&self->touchStates, s);
        }
    const Key *model = (const Key *)&self->settings.model;
    if (!(isModel(self, Name()))) {
        Matrix place = Identity();
        void *registry = getSceneManager();
        self->model = Scene_createModel(SceneManager_find(registry, Name(D_0071B078)), model, &place, self->settings.sharedModel != 0);
        Model_setMatrix((Model *)self->model, EntityTransform_makeMatrix((Entry *)&self->transform));
        ((Model *)self->model)->b32 = 0;
        ((Model *)self->model)->b30 = 0;
        ShapeFiles_applyTo(getShapeFiles(), model, (Model *)self->model);
        CollisionMeshes_attachTo(getCollisionMeshes(), model, (Model *)self->model);
        const Key *clip = (const Key *)&self->settings.animation;
        if (!(isClip(self, Name()))) {
            Skeleton *skeleton = ((Model *)self->model)->skeleton;
            Animator_setMotionByName(skeleton, clip);
            self->animationLength = Animator_getLength(skeleton, 0);
            Model_setMatrix((Model *)self->model, EntityTransform_makeMatrix((Entry *)&self->transform));
        }
    }
    MotionEventSlots_reserveEffects(self->motionEvents, 2);
    *(Machine **)&self->states = NEW(Machine)(self);
    if (isState(self, Name()) || isState(self, Name(D_0071B080))) {
        StateBase *s = NEW(Idle)(Name(D_0071B080));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B098))) {
        StateBase *s = NEW(StateB098)(Name(D_0071B098));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B0A8))) {
        StateBase *s = NEW(StateB0A8)(Name(D_0071B0A8));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B0B8))) {
        StateBase *s = NEW(StateB0B8)(Name(D_0071B0B8));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B0E0))) {
        StateBase *s = NEW(StateB0E0)(Name(D_0071B0E0));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B0F0))) {
        StateBase *s = NEW(StateB0F0)(Name(D_0071B0F0));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B100))) {
        StateBase *s = NEW(StateB100)(Name(D_0071B100));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B110))) {
        StateBase *s = NEW(StateB110)(Name(D_0071B110));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B120))) {
        StateBase *s = NEW(StateB120)(Name(D_0071B120));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B130))) {
        StateBase *s = NEW(StateB130)(Name(D_0071B130));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B140))) {
        StateBase *s = NEW(StateB140)(Name(D_0071B140));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B148))) {
        StateB148 *s = NEW(StateB148);
        self->generator = s->data + 0x4C;
        EntityStateMachine_change(*(Machine **)&self->states, (StateBase *)s);
    } else if (isState(self, Name(D_0071B158))) {
        StateBase *s = NEW(StateB158)(Name(D_0071B158));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B160))) {
        StateBase *s = NEW(StateB160)(Name(D_0071B160));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B170))) {
        StateBase *s = NEW(StateB170)(Name(D_0071B170));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B190))) {
        StateBase *s = (StateBase *)NEW(StateB190);
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B198))) {
        StateBase *s = NEW(StateB198)(Name(D_0071B198));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B1C0))) {
        StateBase *s = NEW(StateB1C0)(Name(D_0071B1C0));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B1D8))) {
        self->animationSpeed = 0.0f;
        StateBase *s = NEW(StateB1D8)(Name(D_0071B1D8));
        EntityStateMachine_change(*(Machine **)&self->states, s);
    } else if (isState(self, Name(D_0071B1E8))) {
        StateBase *s = (StateBase *)NEW(StateB1E8)(self);
        EntityStateMachine_change(*(Machine **)&self->states, s);
        Entity *r = getTrapSingle();
        DashBallHolder_add(r->query(D_0071B030), self);
    }
    if (self->settings.unitScale)
        ((Entry &)self->transform).scale.q = Splat(1.0f);
    *(Machine **)&self->extraStates = NEW(Machine)(self);
    if (self->settings.seesaw)
        {
            StateBase *s = (StateBase *)NEW(ExtraState);
            EntityStateMachine_change(*(Machine **)&self->extraStates, s);
        }
    if (!noShapes(self)) {
        Key name;
        Name unused(D_0071B088);
        name.q[0] = self->settings.shapes.lo;
        name.q[1] = self->settings.shapes.hi;
        self->shapes = NEW(Effect)(name);
    } else {
        self->shapes = 0;
    }
    u8 found;
    if (self->settings.rememberA)
        found = Variables_getNumber(getStageValues(), (const Key *)&self->name);
    else if (self->settings.rememberB)
        found = Variables_getNumber(getGameValues(), (const Key *)&self->name);
    else
        return;
    if (found)
        { self->trigger.fixed = true; self->trigger.on = true; }
}
