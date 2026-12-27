/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "game/entity/PlatformEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Longs __attribute__((vector_size(16)));

struct Context;
/* matching device: pointer types of this caller. */
extern "C" void DbgDraw_construct(Context *) throw();

/* The debug drawing context: a function-local static built on first use (guard D_0072C6C8). */
struct Context {
    u8 data[0x10];
    Context() { DbgDraw_construct(this); }
};

/* matching device: pack each pair of float words, held as two doublewords, before combining the lanes. */
static inline Words vec(f32 x, f32 y, f32 z, f32 w)
{
    Longs zw, xy;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

struct Name;
extern "C" void Octaword_fromText(Name *, const char *) throw();
/* matching device: the signed and unsigned 128-bit types keep the two stores in order. */
struct Name {
    s128 lo, hi;
    Name() { lo = 0; *(u128 *)&hi = 0; }
    Name(u128 a, u128 b) { lo = (s128)a; hi = (s128)b; }
    Name(const char *text) { Octaword_fromText(this, text); }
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

extern "C" {
extern const char D_0071A9C0[], D_0071A9D0[], D_0071A9E8[], D_0071A9F8[], D_0071AA08[], D_0071AA18[];
extern const char D_0071AA28[], D_0071AA38[], D_0071AA48[], D_0071ABE8[];
s32 isDebugDisplayOn();
/* matching device: argument types as this caller passes them. */
void drawDebugSphere(Vec, Words, f32);
/* matching device: argument types as this caller passes them. */
f32 Animator_getTime(Handle *, s32);
/* matching device: argument types as this caller passes them. */
f32 Animator_getLength(Handle *, s32);
/* matching device: pointer types of this caller. */
s32 isTriggerOn(const Name &);
/* matching device: pointer types of this caller. */
f32 PathMotion_getTime(void *);
/* matching device: pointer types of this caller. */
f32 PathMotion_getLength(void *);
void drawDebugTextAt(s128, const char *, ...);
/* matching device: the caller uses the result through its own type. */
Vec getPlayerPosition();
f32 Vector_dot(Vec, Vec);
/* matching device: argument types as this caller passes them. */
void DbgDraw_addLine(Context *, s128, Words, s128, Words);
}

static inline bool hasAction(const PlatformEntity *a, const Name &o)
{
    return sameNameAsm2(a->settings.touchMeaning.lo, o.lo) && sameNameAsm2(a->settings.touchMeaning.hi, o.hi);
}

/* The retail code tests the action name here but does not use the result. */
static inline bool special(const PlatformEntity *a)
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

static inline s32 hasJoint(const PlatformEntity *a)
{
    s32 none = emptyName(a->settings.animation.lo) && emptyName(a->settings.animation.hi);
    return none ^ 1;
}

static inline Vec toWorld(const PlatformEntity *a, Vec p)
{
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, a->local[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, a->local[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, a->local[2], p, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, a->local[3], p, 8, o);
    return o;
}

static inline Path *path(PlatformEntity *self) { return *(Path **)self->pathMotion; }

inline Context &GetD_0072C6E0()
{
    static Context s;
    return s;
}

extern "C" void PlatformEntity_draw(PlatformEntity *self)
{
    if (isDebugDisplayOn())
        drawDebugSphere(toWorld(self, (Vec)vec(0, 0, 0, 1)), vec(0, 1, 0, 1), 10.0f);
    if (!isDebugDisplayOn())
        return;
    s128 last;
    s32 i = 0;
    f32 total = path(self)->vt->length(path(self));
    for (f32 t = 0; t < total; t += 0.1f) {
        Pose pose;
        path(self)->vt->sample(path(self), &pose, 0x111, t);
        /* matching device: an array keeps the unused stack copy. */
        s128 point[1] = { pose.position };
        s128 position = point[0];
        if (i == 0) {
            f32 now = 0, end = 0;
            Model *model = (Model *)self->model;
            if (model && hasJoint(self)) {
                Handle *handle = model->handle;
                if (handle) {
                    now = Animator_getTime(handle, 0);
                    end = Animator_getLength(handle, 0);
                }
            }
            simd::Octaword *roller = &self->settings.roller, *name = &self->name, *pathName = &self->settings.path;
            simd::Octaword *modelName = &self->settings.model;
            simd::Octaword *trigger = &self->settings.trigger, *meaning = &self->settings.touchMeaning;
            s32 kind = isTriggerOn(Name(self->settings.roller.lo, self->settings.roller.hi));
            f64 elapsed = PathMotion_getTime(self->mover);
            f64 length = PathMotion_getLength(self->mover);
            special(self);
            drawDebugTextAt(position, D_0071ABE8, name, pathName, modelName, elapsed, length, now, end, roller, kind,
                          trigger, meaning);
        }
        if (i > 0) {
            Vec d = getPlayerPosition();
            d = __builtin_mips5900_vsub(15, (Vec)position, d, d);
            if (__builtin_sqrtf(Vector_dot(d, d)) < 800.0f) {
                Context &c = GetD_0072C6E0();
                DbgDraw_addLine(&c, last, vec(1, 1, 1, 1), position, vec(1, 1, 1, 1));
            }
        }
        i++;
        last = position;
    }
}
