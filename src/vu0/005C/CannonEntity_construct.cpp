/* Constructor: stores the settings, clears the transforms, starts the aiming state, finds the areas and targets
   by their names and loads the three models. */
#include "game/entity/CannonEntity.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

struct Name {
    u128 a, b;
    bool empty() const { return emptyName(a) && emptyName(b); }
    /* Same test as empty(); the caller already compared the first quad with zero. */
    s32 restEmpty(Words same) const
    {
        Halves packed = __builtin_mips5900_ppach((Halves)(__int128_t)0, (Halves)same);
        __int128_t wide = (__int128_t)packed;
        s64 lanes = wide;
        s32 flag;
        s32 none;
        /* matching device: the result is listed as an output so that its default is set after the first test. */
        asm("nor %0,$0,%2\n\tsltiu %0,%0,1" : "=r"(flag), "=r"(none) : "r"(lanes));
        none = false;
        if (flag)
            none = emptyName(b) != 0;
        return none;
    }
};

struct Matrix;
struct Emitter;

extern "C" {
extern const char D_00716F00[], D_00716F08[];
extern u8 CannonEntity_vtable[], AimingState_vtable[];
extern const Name D_00716E20, D_00716E40, D_00716E60, D_00716E80, D_00716EA0, D_00716EC0, D_00716EE0;
void Entity_construct_base(CannonEntity *, const char *, s32, const void *, s32);
/* matching device: caller types; the matched definition is "void Timer_set(f32 *arg0, f32 fparg0)". */
void Timer_set(void *, f32);
/* matching device: caller types; the matched definition is "f32 Timer_get(f32 *arg0)". */
f32 Timer_get(void *);
void EntityTransform_construct(void *);
/* matching device: caller types; the matched definition is "void EntityTransform_constructFromName(Pose *self, Name name, s32 mode)". */
void EntityTransform_constructFromName(Emitter *, const Name *, s32);
/* matching device: caller types; the matched definition is "void EntityStateMachineHandle_construct(s32 **arg0, s32 arg1)". */
void EntityStateMachineHandle_construct(void *, CannonEntity *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(void *, const Name *);
/* matching device: caller types; the matched definition is "v4sf randomDirectionInSpace(void)". */
u128 randomDirectionInSpace();
f32 fastSin(f32);
f32 fastCos(f32);
/* matching device: caller types; the matched definition is "s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w)". */
u128 simd_Vector_make(f32, f32, f32, f32);
/* matching device: caller types; the matched definition is "void EntityStateMachine_change(Machine *self, State *state)". */
void EntityStateMachine_change(void *, void *);
/* matching device: caller types; the matched definition is "Matrix *EntityTransform_makeMatrix(Object *self)". */
const Matrix *EntityTransform_makeMatrix(Emitter *);
/* matching device: caller types; the matched definition is "void ***getSceneManager(void)". */
void *getSceneManager();
/* matching device: caller types; the matched definition is "s32 SceneManager_find(void ***p, const s128 *name)". */
void *SceneManager_find(void *, const Name &);
/* matching device: caller types; the matched definition is "SceneItem *Scene_createModel(SceneOwner *self, const SceneName &name, const SceneMatrix &matrix, s32 mode)". */
struct Model *Scene_createModel(void *, const Name &, const Matrix *, s32);
/* matching device: caller types; the matched definition is "s32 Model_setMatrix(void *arg0, void *arg1)". */
void Model_setMatrix(struct Model *, const Matrix *);
/* matching device: caller types; the matched definition is "void Animator_setMotionByName(s32 arg0, s32 arg1)". */
void Animator_setMotionByName(void *, const Name &);
void Animator_setFirstTime(void *, f32);
void *_Znwj(u32);
}

struct Emitter {
    u128 q[7];
};

struct Model { u8 pad00[0xFC]; void *motion; };

struct Target {
    void *methods;
    u8 pad04[0x3C];
    u128 position;
};

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack each pair of scalar lanes separately. */
    Words xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline f32 GetX(u128 v)
{
    f32 x;
    /* matching device: read lane X through its low word. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline void setArea(CannonEntity *o, const Emitter &e)
{
    (Words &)((Emitter &)o->areas[0]).q[0] = (const Words &)e.q[0];
    (Words &)((Emitter &)o->areas[0]).q[1] = (const Words &)e.q[1];
    (Words &)((Emitter &)o->areas[0]).q[2] = (const Words &)e.q[2];
    (Words &)((Emitter &)o->areas[0]).q[3] = (const Words &)e.q[3];
    (Words &)((Emitter &)o->areas[0]).q[4] = (const Words &)e.q[4];
    (Words &)((Emitter &)o->areas[0]).q[5] = (const Words &)e.q[5];
    (Words &)((Emitter &)o->areas[0]).q[6] = (const Words &)e.q[6];
}

static inline void setTarget(CannonEntity *o, const Emitter &e)
{
    (Words &)((Emitter &)o->targets[0]).q[0] = (const Words &)e.q[0];
    (Words &)((Emitter &)o->targets[0]).q[1] = (const Words &)e.q[1];
    (Words &)((Emitter &)o->targets[0]).q[2] = (const Words &)e.q[2];
    (Words &)((Emitter &)o->targets[0]).q[3] = (const Words &)e.q[3];
    (Words &)((Emitter &)o->targets[0]).q[4] = (const Words &)e.q[4];
    (Words &)((Emitter &)o->targets[0]).q[5] = (const Words &)e.q[5];
    (Words &)((Emitter &)o->targets[0]).q[6] = (const Words &)e.q[6];
}

static inline Emitter load(const Name &name, s32 mode)
{
    Emitter e;
    EntityTransform_constructFromName(&e, &name, mode);
    return e;
}

static inline f32 Trunc(f32 x)
{
    /* matching device: round toward zero inside the FPU. */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(x));
    return x;
}

extern "C" void CannonEntity_construct(CannonEntity *self, const CannonEntitySettings *settings)
{
    Entity_construct_base(self, D_00716F00, 0xA00, &settings->name, 5);
    *(void **)self = CannonEntity_vtable;
    self->settings = *settings;
    self->frames = 0;
    Timer_set(&self->time, 0.0f);
    EntityTransform_construct((Emitter *)&self->transform);
    EntityTransform_construct(&self->body);
    EntityTransform_construct(&self->barrel);
    Timer_set(&self->f460, 0.0f);
    Timer_set(&self->yaw, 0.0f);
    Timer_set(&self->pitch, 0.0f);
    self->f470 = MakeVec4(0.0f, 0.0f, 0.0f, 1.0f);
    self->touched = false;
    Emitter *e = (Emitter *)self->targets;
    s32 i = 5;
    do {
        EntityTransform_construct(e);
        e++;
        i--;
    } while (i != -1);
    Emitter *l = (Emitter *)self->areas;
    s32 k = 5;
    do {
        EntityTransform_construct(l);
        l++;
        k--;
    } while (k != -1);
    self->target = -1;
    Timer_set(&self->barrelTime, 0.0f);
    self->anyTarget = false;
    (Emitter &)self->transform = load(Name((Name &)self->settings.place), 1);
    ((Emitter &)self->transform).q[2] = MakeVec4(20.0f, 5.0f, 40.0f, 0.0f);
    void *marker = _Znwj(4);
    EntityStateMachineHandle_construct(marker, self);
    self->states = marker;
    Target *target = (Target *)_Znwj(0x50);
    f32 radius = self->settings.radius;
    {
        Name name;
        Octaword_fromText(&name, D_00716F08);
        EntityState_construct_base(target, &name);
    }
    target->methods = AimingState_vtable;
    /* matching device: read lane X into the register that keeps the angle. */
    register f32 turn asm("$f1");
    asm("sll %0,%1,0" : "=r"(turn) : "r"(randomDirectionInSpace()));
    f32 angle;
    if (turn < 0.0f) {
        turn -= 3.1415927f;
        turn -= Trunc(turn / 6.2831855f) * 6.2831855f;
        angle = turn + 3.1415927f;
    } else {
        turn += 3.1415927f;
        turn -= Trunc(turn / 6.2831855f) * 6.2831855f;
        angle = turn - 3.1415927f;
    }
    f32 x = radius * fastCos(angle);
    f32 z = radius * fastSin(angle);
    target->position = simd_Vector_make(x, 0.0f, z, 1.0f);
    EntityStateMachine_change(self->states, target);
    for (i = 0; i < 6; i++) {
        Name name;
        Name picked;
        CannonEntity *slot;
        {
            if (i == 0)
                picked = (Name &)self->settings.areas[0];
            else if (i == 1)
                picked = (Name &)self->settings.areas[1];
            else if (i == 2)
                picked = (Name &)self->settings.areas[2];
            else if (i == 3)
                picked = (Name &)self->settings.areas[3];
            else if (i == 4)
                picked = (Name &)self->settings.areas[4];
            else if (i == 5)
                picked = (Name &)self->settings.areas[5];
            else
                picked.b = picked.a = 0;
            slot = (CannonEntity *)(i + (s32)self);
            u128 low = picked.a;
            u128 high = picked.b;
            Words same = __builtin_mips5900_pceqw((Words)low, (Words)(u128)0);
            /* matching device: store the copy after the comparison. */
            asm("" : "+r"(low), "+r"(high) : "r"(same));
            name.a = low;
            name.b = high;
            s32 present = name.restEmpty(same) ^ 1;
            (u8 &)slot->hasArea[0] = present;
            if (present) {
                /* matching device: scale the index before the call, add the base after it. */
                s32 address = i * (s32)sizeof(Emitter);
                Emitter made = load(name, 0);
                address += (s32)self;
                setArea((CannonEntity *)address, made);
            }
        }
        {
            if (i == 0)
                picked = (Name &)self->settings.targets[0];
            else if (i == 1)
                picked = (Name &)self->settings.targets[1];
            else if (i == 2)
                picked = (Name &)self->settings.targets[2];
            else if (i == 3)
                picked = (Name &)self->settings.targets[3];
            else if (i == 4)
                picked = (Name &)self->settings.targets[4];
            else if (i == 5)
                picked = (Name &)self->settings.targets[5];
            else
                picked.b = picked.a = 0;
            name = picked;
            bool present = !name.empty();
            slot->hasTarget[0] = present;
            if (present) {
                self->anyTarget = true;
                /* matching device: scale the index before the call, add the base after it. */
                s32 address = i * (s32)sizeof(Emitter);
                Emitter made = load(name, 0);
                address += (s32)self;
                setTarget((CannonEntity *)address, made);
            }
        }
    }
    {
        const Matrix *place = EntityTransform_makeMatrix((Emitter *)&self->transform);
        Name file = D_00716E20;
        self->standModel = Scene_createModel(SceneManager_find(getSceneManager(), Name(D_00716E40)), file, place, 0);
    }
    Model_setMatrix((Model *)self->standModel, EntityTransform_makeMatrix((Emitter *)&self->transform));
    {
        const Matrix *place = EntityTransform_makeMatrix((Emitter *)&self->transform);
        Name file = D_00716E60;
        self->bodyModel = Scene_createModel(SceneManager_find(getSceneManager(), Name(D_00716E80)), file, place, 0);
    }
    Model_setMatrix((Model *)self->bodyModel, EntityTransform_makeMatrix((Emitter *)&self->transform));
    {
        const Matrix *place = EntityTransform_makeMatrix((Emitter *)&self->transform);
        Name file = D_00716EA0;
        self->barrelModel = Scene_createModel(SceneManager_find(getSceneManager(), Name(D_00716EC0)), file, place, 0);
    }
    Model_setMatrix((Model *)self->barrelModel, EntityTransform_makeMatrix((Emitter *)&self->transform));
    const Name *source = &D_00716EE0;
    Model *last = (Model *)self->barrelModel;
    Words low = (const Words &)source->a;
    void *motion = last->motion;
    Words high = (const Words &)source->b;
    Name file;
    (Words &)file.a = low;
    (Words &)file.b = high;
    Animator_setMotionByName(motion, file);
    Animator_setFirstTime(motion, Timer_get(&self->barrelTime));
}
