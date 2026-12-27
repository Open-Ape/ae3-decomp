/* matching device: -mvu0-use-vf1-vf31 enables the vector math, and
   -fno-cse-follow-jumps keeps the second read of the target height. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* The lookup fills four rows. Row three supplies the origin. */
struct Matrix { s128 rows[4]; };
struct Target {
    /* Placeholder slots inferred from the indirect call at 0xC. */
    virtual void first();
    virtual void second();
    virtual void third();
    virtual s32 lookup(s128 name, Matrix *matrix);
};
/* Inferred from the two vectors written here. */
struct Camera { Vec eye, focus; };

extern "C" {
extern s128 D_006F9960; /* "target0" */
s128 mgsPlayer_getPosition();
void Matrix_construct(Matrix *);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: whole-quadword halves set the register order of the zero lanes. */
    s128 xy, zw;
    /* matching device: pack the low words of two scalars. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline f32 getZ(s128 v)
{
    v4si high = (v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0);
    f32 z;
    /* matching device: take the low word of the upper half. */
    asm("sll %0,%1,0" : "=r"(z) : "r"(high));
    return z;
}

static inline s128 withZ(s128 v, f32 z)
{
    s128 high = (s128)__builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    /* matching device: pair the replacement Z with W. */
    asm("pextlw %0,%1,%2" : "=r"(high) : "r"(z), "r"(high));
    high = (s128)__builtin_mips5900_prot3w((v4si)high);
    return (s128)__builtin_mips5900_pcpyld((v2di)high, (v2di)v);
}

/* Replaces Z and stores the vector. */
static inline void storeZ(Vec &out, const Vec &v, f32 z)
{
    /* matching device: a second name keeps the low half in its own register. */
    s128 whole = (s128)v;
    s128 low = whole;
    v4si high = (v4si)__builtin_mips5900_pcpyud((v2di)whole, (v2di)whole);
    /* matching device: pair the replacement Z with W. */
    asm("pextlw %0,%1,%2" : "=r"(high) : "r"(z), "r"(high));
    high = __builtin_mips5900_prot3w(high);
    out = (Vec)__builtin_mips5900_pcpyld((v2di)high, (v2di)low);
}

static inline s128 withW(s128 v, f32 w)
{
    v4si high;
    /* matching device: pair the replacement W with Z. */
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(w), "r"(v));
    high = __builtin_mips5900_prot3w(high);
    return (s128)__builtin_mips5900_pcpyld((v2di)high, (v2di)v);
}

static inline s128 add(Vec a, Vec b) { return (s128)__builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline Vec blend(s128 from, Vec to, f32 t)
{
    return (Vec)withW(add(scale((Vec)from, 1.0f - t), scale(to, t)), 1.0f);
}

static inline bool below(const s128 &a, const s128 &b) { return getZ(b) > getZ(a); }

/* The fixed view from the edge of the arena. */
static inline void setEdgeView(Camera *camera, Vec pos)
{
    Vec up = (Vec)pack(0.0f, 150.0f, 0.0f, 0.0f);
    Vec ahead = (Vec)pack(0.0f, 10.0f, 0.0f, 0.0f);
    /* matching device: add the focus first; the last use of pos decides the schedule. */
    Vec focus = (Vec)add(pos, ahead);
    Vec eye = (Vec)add(pos, up);
    camera->eye = eye;
    camera->focus = focus;
    storeZ(camera->eye, eye, -245.0f);
    storeZ(camera->focus, focus, -200.0f);
}

/* Places the boss camera behind the player. Near the edge the view blends into a fixed one. */
extern "C" void MGSBossCamera_followPlayer(Camera *camera, Target *target)
{
    s32 height = 20;
    s128 pos = mgsPlayer_getPosition();
    Matrix m;
    Matrix_construct(&m);
    if (target && (u8)target->lookup(D_006F9960, &m)) {
        s32 behind = below(m.rows[3], pos);
        /* matching device: hide the known range of the flag so its byte test stays. */
        asm("" : "+r"(behind));
        if ((u8)behind) height = 100;
    }

    if (getZ(pos) < -205.0f) {
        setEdgeView(camera, (Vec)pos);
    } else {
        f32 z = getZ(pos);
        if (z < -105.0f) {
            f32 t = (z - -105.0f) * -0.01f;
            s128 eye = add((Vec)pos, (Vec)pack(0.0f, height + 20, -150.0f, 0.0f));
            s128 focus = add((Vec)pos, (Vec)pack(0.0f, 10.0f, 0.0f, 0.0f));
            if (getZ(eye) < -245.0f) eye = withZ(eye, -245.0f);
            setEdgeView(camera, (Vec)pos);
            camera->eye = blend(eye, camera->eye, t);
            camera->focus = blend(focus, camera->focus, t);
        } else {
            Vec eye = (Vec)add((Vec)pos, (Vec)pack(0.0f, height + 20, -150.0f, 0.0f));
            camera->eye = eye;
            camera->focus = (Vec)add((Vec)pos, (Vec)pack(0.0f, 10.0f, 0.0f, 0.0f));
            if (getZ((s128)eye) < -245.0f) storeZ(camera->eye, eye, -245.0f);
        }
    }
}
