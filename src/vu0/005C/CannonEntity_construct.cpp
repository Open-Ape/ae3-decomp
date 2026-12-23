/* Constructor: stores the settings, clears the transforms, starts the aiming state, finds the areas and targets
   by their names and loads the three models. */
#include "game/entity/CannonEntity.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline s32 equal(u128 a, u128 b)
{
    Words eq = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(__int128_t)0, (Halves)eq);
    __int128_t wide = (__int128_t)packed;
    s64 lanes = wide;
    lanes = ~lanes;
    s32 flag;
    /* matching device: keep the final test in a flag register. */
    asm("sltiu %0,%1,1" : "=r"(flag) : "r"(lanes));
    return flag;
}

struct Name {
    u128 a, b;
    bool empty() const { return equal(a, 0) && equal(b, 0); }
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
            none = equal(b, 0) != 0;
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
void func_00379864(void *);
/* matching device: caller types; the matched definition is "void func_00379B9C(Pose *self, Name name, s32 mode)". */
void func_00379B9C(Emitter *, const Name *, s32);
/* matching device: caller types; the matched definition is "void func_00378AEC(s32 **arg0, s32 arg1)". */
void func_00378AEC(void *, CannonEntity *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(void *, const Name *);
/* matching device: caller types; the matched definition is "v4sf func_00359D08(void)". */
u128 func_00359D08();
f32 fastSin(f32);
f32 fastCos(f32);
/* matching device: caller types; the matched definition is "s128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w)". */
u128 func_0044BD3C(f32, f32, f32, f32);
/* matching device: caller types; the matched definition is "void EntityStateMachine_change(Machine *self, State *state)". */
void EntityStateMachine_change(void *, void *);
/* matching device: caller types; the matched definition is "Matrix *func_0037A1CC(Object *self)". */
const Matrix *func_0037A1CC(Emitter *);
/* matching device: caller types; the matched definition is "void ***func_00281870(void)". */
void *func_00281870();
/* matching device: caller types; the matched definition is "s32 func_0028197C(void ***p, const s128 *name)". */
void *func_0028197C(void *, const Name &);
/* matching device: caller types; the matched definition is "SceneItem *func_0027F8CC(SceneOwner *self, const SceneName &name, const SceneMatrix &matrix, s32 mode)". */
struct Model *func_0027F8CC(void *, const Name &, const Matrix *, s32);
/* matching device: caller types; the matched definition is "s32 func_00267F8C(void *arg0, void *arg1)". */
void func_00267F8C(struct Model *, const Matrix *);
/* matching device: caller types; the matched definition is "void func_0023C3D8(s32 arg0, s32 arg1)". */
void func_0023C3D8(void *, const Name &);
void func_0023C898(void *, f32);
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
    func_00379B9C(&e, &name, mode);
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
    func_00379864((Emitter *)&self->transform);
    func_00379864(&self->body);
    func_00379864(&self->barrel);
    Timer_set(&self->f460, 0.0f);
    Timer_set(&self->yaw, 0.0f);
    Timer_set(&self->pitch, 0.0f);
    (u128 &)self->f470 = MakeVec4(0.0f, 0.0f, 0.0f, 1.0f);
    self->touched = false;
    Emitter *e = (Emitter *)self->targets;
    s32 i = 5;
    do {
        func_00379864(e);
        e++;
        i--;
    } while (i != -1);
    Emitter *l = (Emitter *)self->areas;
    s32 k = 5;
    do {
        func_00379864(l);
        l++;
        k--;
    } while (k != -1);
    self->target = -1;
    Timer_set(&self->barrelTime, 0.0f);
    self->anyTarget = false;
    (Emitter &)self->transform = load(Name((Name &)self->settings.place), 1);
    ((Emitter &)self->transform).q[2] = MakeVec4(20.0f, 5.0f, 40.0f, 0.0f);
    void *marker = _Znwj(4);
    func_00378AEC(marker, self);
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
    asm("sll %0,%1,0" : "=r"(turn) : "r"(func_00359D08()));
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
    target->position = func_0044BD3C(x, 0.0f, z, 1.0f);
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
        const Matrix *place = func_0037A1CC((Emitter *)&self->transform);
        Name file = D_00716E20;
        self->standModel = func_0027F8CC(func_0028197C(func_00281870(), Name(D_00716E40)), file, place, 0);
    }
    func_00267F8C((Model *)self->standModel, func_0037A1CC((Emitter *)&self->transform));
    {
        const Matrix *place = func_0037A1CC((Emitter *)&self->transform);
        Name file = D_00716E60;
        self->bodyModel = func_0027F8CC(func_0028197C(func_00281870(), Name(D_00716E80)), file, place, 0);
    }
    func_00267F8C((Model *)self->bodyModel, func_0037A1CC((Emitter *)&self->transform));
    {
        const Matrix *place = func_0037A1CC((Emitter *)&self->transform);
        Name file = D_00716EA0;
        self->barrelModel = func_0027F8CC(func_0028197C(func_00281870(), Name(D_00716EC0)), file, place, 0);
    }
    func_00267F8C((Model *)self->barrelModel, func_0037A1CC((Emitter *)&self->transform));
    const Name *source = &D_00716EE0;
    Model *last = (Model *)self->barrelModel;
    Words low = (const Words &)source->a;
    void *motion = last->motion;
    Words high = (const Words &)source->b;
    Name file;
    (Words &)file.a = low;
    (Words &)file.b = high;
    func_0023C3D8(motion, file);
    func_0023C898(motion, Timer_get(&self->barrelTime));
}
