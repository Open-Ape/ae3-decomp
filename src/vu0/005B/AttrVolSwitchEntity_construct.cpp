/* Constructor of a placed character: loads the model by name, applies its start clip, sets up the two
 * side poses and up to four extra part poses, and creates the controller and the drawing item.
 * Built with -mvu0-use-vf1-vf31 for the identity matrices from vf0. */
#include "game/entity/AttrVolSwitchEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float v4sf __attribute__((mode(V4SF)));
/* matching device: vf0 supplies the basis vector (0, 0, 0, 1). */
register v4sf vf0 asm("vf0");

/* Asset names are compared and copied as two quadwords. */
struct Name {
    enum FirstHalf { kFirstHalf };
    s128 lo; mutable s128 hi;
    Name() { lo = 0; hi = 0; }
    Name(FirstHalf) { *(m2c_ee_v4si *)&lo = (m2c_ee_v4si)(s128)0; }
    Name(const Name &n) { *this = n; }
    bool Empty() const;
};

inline bool Name::Empty() const { bool same = false; if (emptyName(lo)) same = emptyName(hi); return same; }

struct Vector {
    s128 q;
    Vector() {}
    Vector(s128 v) : q((s128)v) {}
};
struct Matrix;
struct Sub { s128 q[7]; };
struct Model { u8 pad[0xFC]; s32 id; };
struct Data {
    Vector position, direction;
    Model *model;
    Data(Model *m, const Vector &p, const Vector &d = Vector()) : position(p), direction(d), model(m) {}
};
struct Handler { void (**methods)(Handler *, Data *); };

struct StopState { const char *methods; u8 pad[0x3C]; f32 timer; u8 pad44[12]; };

/* matching device: the calls below are declared with the types used here; the definitions of Animator_setMotionByName, SceneManager_find,
 * Scene_createModel, ShapeFiles_applyTo, CollisionMeshes_attachTo and EntityStateMachineHandle_construct take plain words or fewer arguments. */
extern "C" {
extern const char D_007158B0[], D_007158C0[], D_007158C8[];
extern const char AttrVolSwitchEntity_vtable[], AttrVolSwitchTrigger_vtable[], AttrVolSwitch_VStop_vtable[];
void Entity_construct_base(AttrVolSwitchEntity *, const char *, s32, const Name *, s32);
void Matrix_construct(Matrix *);
void *getSceneManager();
void *SceneManager_find(void *, const Name &);
Name Octaword_fromText(const char *);
Model *Scene_createModel(void *, const Name *, const Matrix *, s32);
void Timer_set(f32 *, f32);
void EntityTransform_construct(Sub *);
void MessagePipe_construct(void *);
void Animator_setMotionByName(s32, const Name *);
Sub EntityTransform_constructFromName(const Name &, s32);
void *getShapeFiles();
void ShapeFiles_applyTo(void *, const Name *, Model *);
void *getCollisionMeshes();
void CollisionMeshes_attachTo(void *, const Name *, Model *);
void EntityStateMachineHandle_construct(void *, AttrVolSwitchEntity *);
void EntityState_construct_base(StopState *, const Name &);
void EntityStateMachine_change(void *, StopState *);
void AttrVolSwitchVolumeSource_construct(void *, AttrVolSwitchEntity *);
void attrVolumes_addSource(void *);
}
void *operator new(unsigned int);
inline void *operator new(unsigned int, void *p) { return p; }
struct Part : Sub { Part() { EntityTransform_construct(this); } };
struct Parts { Part part[4]; };

struct Matrix {
    s128 q[4];
    Matrix() { Matrix_construct(this); }
    Matrix(int) {}
};

static inline void SetIdentity(Matrix &out)
{
    Matrix work;
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vf0));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    work.q[1] = y;
    work.q[2] = z;
    work.q[3] = w;
    work.q[0] = x;
    out = work;
}

/* Clears the part state and tells whether no clip is named.
 * matching device: the memory operands fix the order of the stores around the first half of the test. */
static inline bool NoAnimation(AttrVolSwitchEntity *self, const Name &none)
{
    bool same = false;
    s32 first;
    u64 mask = equalWords(self->settings.animation.lo, 0);
    self->levelCount = 0;
    asm("nor %0,$0,%1" : "=r"(mask) : "r"(mask), "m"(none.lo));
    /* matching device: stored as a vector, which may alias every other type. */
    *(m2c_ee_v4si *)&none.hi = (m2c_ee_v4si)(s128)0;
    asm("sltiu %0,%1,1" : "=r"(first) : "r"(mask), "m"(self->f474));
    self->level = 0;
    self->f474 = false;
    if (first) same = emptyName(self->settings.animation.hi);
    return same;
}
static inline __attribute__((always_inline)) Name partName(AttrVolSwitchEntity *self, s32 i)
{
    if (i == 0) return (Name &)self->settings.levels[0];
    if (i == 1) return (Name &)self->settings.levels[1];
    if (i == 2) return (Name &)self->settings.levels[2];
    if (i == 3) return (Name &)self->settings.levels[3];
    return Name();
}

extern "C" void AttrVolSwitchEntity_construct(AttrVolSwitchEntity *self, const AttrVolSwitchEntitySettings *settings)
{
    Entity_construct_base(self, D_007158B0, sizeof(AttrVolSwitchEntity), (const Name *)&settings->name, 5);
    *(const char **)self = AttrVolSwitchEntity_vtable;
    bool swap = settings->on;
    self->trigger.on = swap;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.vtable = (const TriggerPartMethods *)AttrVolSwitchTrigger_vtable;
    self->trigger.value = 0;
    self->trigger.next = swap;
    self->owner = self;
    self->settings = *settings;
    {
        Matrix m(0);
        SetIdentity(m);
        self->model = Scene_createModel(SceneManager_find(getSceneManager(), Octaword_fromText(D_007158C0)), (const Name *)&settings->model, &m, 0);
    }
    ((Data &)self->modelData).position = Vector(m2c_ee_vec4_bits(0, 0, 0, 1));
    ((Data &)self->modelData).direction = Vector(m2c_ee_vec4_bits(0, 0, 1, 0));
    ((Data &)self->modelData).model = (Model *)self->model;
    Timer_set(&self->time, 0);
    Matrix_construct((Matrix *)self->f280);
    Matrix_construct((Matrix *)self->f2C0);
    EntityTransform_construct((Sub *)&self->top);
    EntityTransform_construct((Sub *)&self->bottom);
    EntityTransform_construct((Sub *)&self->current);
    self->handle[0] = 0;
    Timer_set(&self->f470, 0);
    MessagePipe_construct(self->messages);
    Sub *part = (Sub *)self->levels;
    s32 n = 3;
    do EntityTransform_construct(part++); while (--n != -1);
    const Name *anim = (const Name *)&self->settings.animation;
    if (!NoAnimation(self, Name(Name::kFirstHalf))) Animator_setMotionByName(((Model *)self->model)->id, anim);
    (Data &)self->modelData = Data((Model *)self->model, Vector(m2c_ee_vec4_bits(0, 0, 0, 1)));
    (Sub &)self->top = EntityTransform_constructFromName(Name((const Name &)settings->top), 0);
    (Sub &)self->bottom = EntityTransform_constructFromName(Name((const Name &)settings->bottom), 0);
    AttrVolSwitchEntityTransform *primary = &self->top;
    if (settings->on) primary = &self->bottom;
    AttrVolSwitchEntityTransform *secondary = &self->top;
    if (settings->on != 1) secondary = &self->bottom;
    s32 same = false;
    u64 mask = equalWords(self->settings.levels[0].lo, 0);
    /* matching device: invert the packed comparison flags as one doubleword. */
    asm("nor %0,$0,%1" : "=r"(mask) : "r"(mask));
    s32 first;
    /* matching device: the memory operands and the two empty statements order the test among the copied quadwords. */
    asm("sltiu %0,%1,1" : "=r"(first) : "r"(mask), "m"(self->now));
    asm("" : "=m"(self->now) : "m"(self->now));
    asm("" : "+r"(first) : "m"(self->now), "m"(((Sub &)self->bottom).q[0]));
    self->now = primary;
    self->before = secondary;
    if (first) same = (u8)(emptyName(self->settings.levels[0].hi) != 0);
    /* matching device: the flag is a word that is tested as a byte. */
    if ((same & 0xFF) == 0) {
        for (s32 i = 0; i < 4; i++) {
            Name name = partName(self, i);
            if (!name.Empty()) {
                s32 slot = i * sizeof(Sub);
                Sub part = EntityTransform_constructFromName(name, 0);
                slot += (s32)self;
                ((Sub &)((AttrVolSwitchEntity *)slot)->levels[0]).q[0] = part.q[0];
                ((Sub &)((AttrVolSwitchEntity *)slot)->levels[0]).q[1] = part.q[1];
                ((Sub &)((AttrVolSwitchEntity *)slot)->levels[0]).q[2] = part.q[2];
                ((Sub &)((AttrVolSwitchEntity *)slot)->levels[0]).q[3] = part.q[3];
                ((Sub &)((AttrVolSwitchEntity *)slot)->levels[0]).q[4] = part.q[4];
                ((Sub &)((AttrVolSwitchEntity *)slot)->levels[0]).q[5] = part.q[5];
                ((Sub &)((AttrVolSwitchEntity *)slot)->levels[0]).q[6] = part.q[6];
                self->levelCount++;
            }
        }
        self->now = &self->levels[0];
        self->before = &self->levels[1];
    }
    if (self->settings.handler) ((Handler *)self->settings.handler)->methods[0]((Handler *)self->settings.handler, (Data *)&self->modelData);
    ShapeFiles_applyTo(getShapeFiles(), (const Name *)&settings->model, (Model *)self->model);
    CollisionMeshes_attachTo(getCollisionMeshes(), (const Name *)&settings->model, (Model *)self->model);
    {
        Matrix m(0);
        SetIdentity(m);
        (Matrix &)self->f280[0] = m;
        (Matrix &)self->f2C0[0] = m;
    }
    void *control = operator new(4);
    EntityStateMachineHandle_construct(control, self);
    self->states = control;
    StopState *child = (StopState *)operator new(sizeof(StopState));
    EntityState_construct_base(child, Octaword_fromText(D_007158C8));
    child->methods = AttrVolSwitch_VStop_vtable;
    Timer_set(&child->timer, 0);
    EntityStateMachine_change(self->states, child);
    (Sub &)self->current = *(Sub *)self->now;
    void *item = operator new(0x80);
    AttrVolSwitchVolumeSource_construct(item, self);
    self->volume = item;
    attrVolumes_addSource(item);
}
