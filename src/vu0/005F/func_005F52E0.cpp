/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
typedef long long Longs __attribute__((vector_size(16)));

struct Context;
/* matching device: pointer types of this caller. */
extern "C" void func_002478EC(Context *) throw();

/* The debug drawing context: a function-local static built on first use (guard D_0072C6C8). */
struct Context {
    u8 data[0x10];
    Context() { func_002478EC(this); }
};

/* matching device: pack each pair of float words, held as two doublewords, before combining the lanes. */
static inline Words vec(f32 x, f32 y, f32 z, f32 w)
{
    Longs zw, xy;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline bool equal(s128 a, s128 b)
{
    Halves p = (Halves)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    /* matching device: invert the packed comparison in t7 so that the zero test stays apart from the branch. */
    register s32 r asm("t7");
    asm("nor %0,$0,%1" : "=r"(r) : "r"(p));
    r = !r;
    return r;
}

struct Name;
extern "C" void func_0035AB88(Name *, const char *) throw();
/* matching device: the signed and unsigned 128-bit types keep the two stores in order. */
struct Name {
    s128 lo, hi;
    Name() { lo = 0; *(u128 *)&hi = 0; }
    Name(u128 a, u128 b) { lo = (s128)a; hi = (s128)b; }
    Name(const char *text) { func_0035AB88(this, text); }
};

struct Matrix {
    Vec x, y, z, w;
};

struct Pose { s128 position, rotation, scale; };
struct Path;
struct PathTable {
    void *pad[6];
    f32 (*length)(Path *);
    void (*sample)(Path *, Pose *, s32, f32);
};
struct Path { PathTable *vt; };
struct Handle;
struct Model { u8 pad[0xFC]; Handle *handle; };
struct Timer { u8 pad[0x40]; };

/* Layout inferred from the printed names, the path calls and the debug marker. */
struct Actor {
    u8 pad[0x10];
    Name name;
    u8 pad30[0x80];
    Name group, joint;
    u8 padF0[0x30];
    Name state;
    u8 pad140[0x10];
    Name next, motion;
    u8 pad190[0x70];
    Name action;
    u8 pad220[0x90];
    Model *model;
    u8 pad2B4[0x4C];
    Matrix world;
    u8 pad340[0x40];
    Timer timer;
    u8 pad3C0[0x40];
    Path **path;
};

extern "C" {
extern const char D_0071A9C0[], D_0071A9D0[], D_0071A9E8[], D_0071A9F8[], D_0071AA08[], D_0071AA18[];
extern const char D_0071AA28[], D_0071AA38[], D_0071AA48[], D_0071ABE8[];
s32 func_0037A7AC();
/* matching device: argument types as this caller passes them. */
void func_003794F8(Vec, Words, f32);
/* matching device: argument types as this caller passes them. */
f32 func_0023CAC8(Handle *, s32);
/* matching device: argument types as this caller passes them. */
f32 func_0023CAE8(Handle *, s32);
/* matching device: pointer types of this caller. */
s32 func_0037AB94(const Name &);
/* matching device: pointer types of this caller. */
f32 func_0037FCC0(Timer *);
/* matching device: pointer types of this caller. */
f32 func_0037FE68(Timer *);
void func_0037A598(s128, const char *, ...);
/* matching device: the caller uses the result through its own type. */
Vec func_0037A948();
f32 func_004748AC(Vec, Vec);
/* matching device: argument types as this caller passes them. */
void func_00247A9C(Context *, s128, Words, s128, Words);
}

static inline bool hasAction(const Actor *a, const Name &o)
{
    return equal(a->action.lo, o.lo) && equal(a->action.hi, o.hi);
}

/* The retail code tests the action name here but does not use the result. */
static inline bool special(const Actor *a)
{
#ifdef VERSION_SCPS_15096
    return hasAction(a, Name()) || hasAction(a, Name(D_0071A9C0)) || hasAction(a, Name(D_0071A9E8))
        || hasAction(a, Name(D_0071A9F8)) || hasAction(a, Name(D_0071AA08)) || hasAction(a, Name(D_0071AA18))
        || hasAction(a, Name(D_0071AA28)) || hasAction(a, Name(D_0071AA38)) || hasAction(a, Name(D_0071AA48));
#else
    return hasAction(a, Name()) || hasAction(a, Name(D_0071A9C0)) || hasAction(a, Name(D_0071A9D0))
        || hasAction(a, Name(D_0071A9E8)) || hasAction(a, Name(D_0071A9F8)) || hasAction(a, Name(D_0071AA08))
        || hasAction(a, Name(D_0071AA18)) || hasAction(a, Name(D_0071AA28)) || hasAction(a, Name(D_0071AA38))
        || hasAction(a, Name(D_0071AA48));
#endif
}

static inline s32 hasJoint(const Actor *a)
{
    s32 none = equal(a->joint.lo, 0) && equal(a->joint.hi, 0);
    return none ^ 1;
}

static inline Vec toWorld(const Actor *a, Vec p)
{
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, a->world.x, p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, a->world.y, p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, a->world.z, p, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, a->world.w, p, 8, o);
    return o;
}

inline Context &GetD_0072C6E0()
{
    static Context s;
    return s;
}

extern "C" void func_005F52E0(Actor *self)
{
    if (func_0037A7AC())
        func_003794F8(toWorld(self, (Vec)vec(0, 0, 0, 1)), vec(0, 1, 0, 1), 10.0f);
    if (!func_0037A7AC())
        return;
    s128 last;
    s32 i = 0;
    f32 total = (*self->path)->vt->length(*self->path);
    for (f32 t = 0; t < total; t += 0.1f) {
        Pose pose;
        (*self->path)->vt->sample(*self->path, &pose, 0x111, t);
        /* matching device: an array keeps the unused stack copy. */
        s128 point[1] = { pose.position };
        s128 position = point[0];
        if (i == 0) {
            f32 now = 0, end = 0;
            Model *model = self->model;
            if (model && hasJoint(self)) {
                Handle *handle = model->handle;
                if (handle) {
                    now = func_0023CAC8(handle, 0);
                    end = func_0023CAE8(handle, 0);
                }
            }
            Name *motion = &self->motion, *name = &self->name, *state = &self->state, *group = &self->group;
            Name *next = &self->next, *action = &self->action;
            s32 kind = func_0037AB94(Name(*(u128 *)&self->motion.lo, *(u128 *)&self->motion.hi));
            f64 elapsed = func_0037FCC0(&self->timer);
            f64 length = func_0037FE68(&self->timer);
            special(self);
            func_0037A598(position, D_0071ABE8, name, state, group, elapsed, length, now, end, motion, kind, next, action);
        }
        if (i > 0) {
            Vec d = func_0037A948();
            d = __builtin_mips5900_vsub(15, (Vec)position, d, d);
            if (__builtin_sqrtf(func_004748AC(d, d)) < 800.0f) {
                Context &c = GetD_0072C6E0();
                func_00247A9C(&c, last, vec(1, 1, 1, 1), position, vec(1, 1, 1, 1));
            }
        }
        i++;
        last = position;
    }
}
