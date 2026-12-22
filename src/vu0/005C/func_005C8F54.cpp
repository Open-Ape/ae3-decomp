/* Constructor of an area effect: stores the definition, clears the emitters, creates the marker and its first
   target, builds the optional emitters and the three models. Names are inferred. */
#include "common.h"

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
struct Obj;

extern "C" {
extern const char D_00716F00[], D_00716F08[];
extern u8 D_006B4710[], D_006B4748[];
extern const Name D_00716E20, D_00716E40, D_00716E60, D_00716E80, D_00716EA0, D_00716EC0, D_00716EE0;
void func_0020AE70(Obj *, const char *, s32, const void *, s32);
/* matching device: caller types; the matched definition is "void func_0037A6DC(f32 *arg0, f32 fparg0)". */
void func_0037A6DC(void *, f32);
/* matching device: caller types; the matched definition is "f32 func_0037A6E4(f32 *arg0)". */
f32 func_0037A6E4(void *);
void func_00379864(void *);
/* matching device: caller types; the matched definition is "void func_00379B9C(Pose *self, Name name, s32 mode)". */
void func_00379B9C(Emitter *, const Name *, s32);
/* matching device: caller types; the matched definition is "void func_00378AEC(s32 **arg0, s32 arg1)". */
void func_00378AEC(void *, Obj *);
void func_0035AB88(Name *, const char *);
void func_00378100(void *, const Name *);
/* matching device: caller types; the matched definition is "v4sf func_00359D08(void)". */
u128 func_00359D08();
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
/* matching device: caller types; the matched definition is "s128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w)". */
u128 func_0044BD3C(f32, f32, f32, f32);
/* matching device: caller types; the matched definition is "void func_00378820(Machine *self, State *state)". */
void func_00378820(void *, void *);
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

struct Timer {
    f32 value;
};

struct Emitter {
    u128 q[7];
};

struct Definition {
    u8 pad00[0x40];
    Name main;
    f32 radius;
    u8 pad64[0xC];
    Name loops[6];
    Name bursts[6];
    u8 pad1F0[0xB0];
};

struct Model { u8 pad00[0xFC]; void *motion; };

struct Target {
    void *methods;
    u8 pad04[0x3C];
    u128 position;
};

struct Obj {
    void *methods;
    u8 pad04[0x5C];
    Definition def;
    s32 state;
    Timer timer;
    u8 pad308[8];
    Emitter body, second, third;
    Timer timers[3];
    u8 pad46C[4];
    u128 center;
    void *marker;
    bool flag;
    bool hasBurst[6];
    u8 pad48B[5];
    Emitter bursts[6];
    u8 hasLoop[6];
    u8 pad736[10];
    Emitter loops[6];
    s32 index;
    Model *models[3];
    Timer fade;
    bool any;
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

static inline void setLoops(Obj *o, const Emitter &e)
{
    (Words &)o->loops[0].q[0] = (const Words &)e.q[0];
    (Words &)o->loops[0].q[1] = (const Words &)e.q[1];
    (Words &)o->loops[0].q[2] = (const Words &)e.q[2];
    (Words &)o->loops[0].q[3] = (const Words &)e.q[3];
    (Words &)o->loops[0].q[4] = (const Words &)e.q[4];
    (Words &)o->loops[0].q[5] = (const Words &)e.q[5];
    (Words &)o->loops[0].q[6] = (const Words &)e.q[6];
}

static inline void setBursts(Obj *o, const Emitter &e)
{
    (Words &)o->bursts[0].q[0] = (const Words &)e.q[0];
    (Words &)o->bursts[0].q[1] = (const Words &)e.q[1];
    (Words &)o->bursts[0].q[2] = (const Words &)e.q[2];
    (Words &)o->bursts[0].q[3] = (const Words &)e.q[3];
    (Words &)o->bursts[0].q[4] = (const Words &)e.q[4];
    (Words &)o->bursts[0].q[5] = (const Words &)e.q[5];
    (Words &)o->bursts[0].q[6] = (const Words &)e.q[6];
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

extern "C" void func_005C8F54(Obj *self, const Definition *def)
{
    func_0020AE70(self, D_00716F00, 0xA00, (const u8 *)def + 0x20, 5);
    self->methods = D_006B4710;
    self->def = *def;
    self->state = 0;
    func_0037A6DC(&self->timer, 0.0f);
    func_00379864(&self->body);
    func_00379864(&self->second);
    func_00379864(&self->third);
    func_0037A6DC(&self->timers[0], 0.0f);
    func_0037A6DC(&self->timers[1], 0.0f);
    func_0037A6DC(&self->timers[2], 0.0f);
    self->center = MakeVec4(0.0f, 0.0f, 0.0f, 1.0f);
    self->flag = false;
    Emitter *e = self->bursts;
    s32 i = 5;
    do {
        func_00379864(e);
        e++;
        i--;
    } while (i != -1);
    Emitter *l = self->loops;
    s32 k = 5;
    do {
        func_00379864(l);
        l++;
        k--;
    } while (k != -1);
    self->index = -1;
    func_0037A6DC(&self->fade, 0.0f);
    self->any = false;
    self->body = load(Name(self->def.main), 1);
    self->body.q[2] = MakeVec4(20.0f, 5.0f, 40.0f, 0.0f);
    void *marker = _Znwj(4);
    func_00378AEC(marker, self);
    self->marker = marker;
    Target *target = (Target *)_Znwj(0x50);
    f32 radius = self->def.radius;
    {
        Name name;
        func_0035AB88(&name, D_00716F08);
        func_00378100(target, &name);
    }
    target->methods = D_006B4748;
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
    f32 x = radius * func_0036DBF4(angle);
    f32 z = radius * func_0036DA14(angle);
    target->position = func_0044BD3C(x, 0.0f, z, 1.0f);
    func_00378820(self->marker, target);
    for (i = 0; i < 6; i++) {
        Name name;
        Name picked;
        Obj *slot;
        {
            if (i == 0)
                picked = self->def.loops[0];
            else if (i == 1)
                picked = self->def.loops[1];
            else if (i == 2)
                picked = self->def.loops[2];
            else if (i == 3)
                picked = self->def.loops[3];
            else if (i == 4)
                picked = self->def.loops[4];
            else if (i == 5)
                picked = self->def.loops[5];
            else
                picked.b = picked.a = 0;
            slot = (Obj *)(i + (s32)self);
            u128 low = picked.a;
            u128 high = picked.b;
            Words same = __builtin_mips5900_pceqw((Words)low, (Words)(u128)0);
            /* matching device: store the copy after the comparison. */
            asm("" : "+r"(low), "+r"(high) : "r"(same));
            name.a = low;
            name.b = high;
            s32 present = name.restEmpty(same) ^ 1;
            slot->hasLoop[0] = present;
            if (present) {
                /* matching device: scale the index before the call, add the base after it. */
                s32 address = i * (s32)sizeof(Emitter);
                Emitter made = load(name, 0);
                address += (s32)self;
                setLoops((Obj *)address, made);
            }
        }
        {
            if (i == 0)
                picked = self->def.bursts[0];
            else if (i == 1)
                picked = self->def.bursts[1];
            else if (i == 2)
                picked = self->def.bursts[2];
            else if (i == 3)
                picked = self->def.bursts[3];
            else if (i == 4)
                picked = self->def.bursts[4];
            else if (i == 5)
                picked = self->def.bursts[5];
            else
                picked.b = picked.a = 0;
            name = picked;
            bool present = !name.empty();
            slot->hasBurst[0] = present;
            if (present) {
                self->any = true;
                /* matching device: scale the index before the call, add the base after it. */
                s32 address = i * (s32)sizeof(Emitter);
                Emitter made = load(name, 0);
                address += (s32)self;
                setBursts((Obj *)address, made);
            }
        }
    }
    {
        const Matrix *place = func_0037A1CC(&self->body);
        Name file = D_00716E20;
        self->models[0] = func_0027F8CC(func_0028197C(func_00281870(), Name(D_00716E40)), file, place, 0);
    }
    func_00267F8C(self->models[0], func_0037A1CC(&self->body));
    {
        const Matrix *place = func_0037A1CC(&self->body);
        Name file = D_00716E60;
        self->models[1] = func_0027F8CC(func_0028197C(func_00281870(), Name(D_00716E80)), file, place, 0);
    }
    func_00267F8C(self->models[1], func_0037A1CC(&self->body));
    {
        const Matrix *place = func_0037A1CC(&self->body);
        Name file = D_00716EA0;
        self->models[2] = func_0027F8CC(func_0028197C(func_00281870(), Name(D_00716EC0)), file, place, 0);
    }
    func_00267F8C(self->models[2], func_0037A1CC(&self->body));
    const Name *source = &D_00716EE0;
    Model *last = self->models[2];
    Words low = (const Words &)source->a;
    void *motion = last->motion;
    Words high = (const Words &)source->b;
    Name file;
    (Words &)file.a = low;
    (Words &)file.b = high;
    func_0023C3D8(motion, file);
    func_0023C898(motion, func_0037A6E4(&self->fade));
}
