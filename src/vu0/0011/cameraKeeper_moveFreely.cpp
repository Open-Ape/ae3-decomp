#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 makes the unit vector available in vf0. */
register Vec unit asm("vf0");

struct Vec4 {
    u128 q;
};
struct Matrix { u128 x, y, z, w; };
struct Input { u32 buttons, pad; f32 x, z, turn, pitch; };
extern "C" {
extern f32 D_006318A0, D_006318A4;
extern void *D_0064943C;
extern Input pads_states;
extern const char D_006C4000[];
/* matching device: the camera vectors are unsigned quadwords here; the matched definitions use s128. */
u128 cameraKeeper_getPosition(void *);
u128 cameraKeeper_getTarget(void *);
void cameraKeeper_setPosition(void *, u128);
void cameraKeeper_setTarget(void *, u128);
void *debugText_get(void);
void DebugText_moveTo(void *, s32, s32);
/* matching device: the matched definition is variadic with a word first; this call passes the printer and one string. */
void DebugText_print(void *, char *);
/* matching device: typed matrix pointers; the matched definitions return a character and a vector pointer. */
Matrix *SceneCamera_getMatrix(void *);
void Matrix_construct(void *);
Matrix *Matrix_invert(Matrix *, const Matrix *);
f32 simd_Vector_get(u128, s32);
u128 simd_Vector_with(u128, s32, f32);
f32 sinf(f32);
f32 cosf(f32);
int snprintf(char *, unsigned int, const char *, ...);
}

static inline f32 lowWord(u128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline u128 shiftDown(u128 v, s32 bytes)
{
    u128 t;
    /* matching device: preserve the shift latency before extracting the selected lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(bytes), "r"(v));
    return t;
}
static inline f32 getLane(u128 v, s32 i) { return lowWord(shiftDown(v, i * 4)); }
static inline u128 setLane(u128 v, s32 i, f32 f) { return simd_Vector_with(v, i, f); }
/* The lane write expanded in place; simd_Vector_with is the out-of-line copy of the same helper. */
static inline u128 setLaneInline(u128 old, s32 i, f32 value)
{
    v2di mask, word;
    s32 shift;
    mask = (v2di)(u128)0xFFFFFFFF;
    shift = 16 - i * 4;
    /* matching device: mask the low word of the value. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate the word and the mask with one shift amount. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1" : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)old, mask), word);
}

/* A reference to one float lane of a vector. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const { return getLane(p->q, i); }
    void operator=(f32 v) const { p->q = setLane(p->q, i, v); }
    /* The copy reads the source lane through the out-of-line getter first. */
    void operator=(const ElemRef &o) const
    {
        f32 v = simd_Vector_get(o.p->q, o.i);
        p->q = setLane(p->q, i, v);
    }
    void set(f32 v) const { p->q = setLaneInline(p->q, i, v); }
};
static inline ElemRef at(u128 &v, s32 i) { return ElemRef((Vec4 *)&v, i); }

static inline Matrix inverse(const Matrix &a)
{
    Matrix r;
    Matrix_construct(&r);
    return *Matrix_invert(&r, &a);
}
static inline u128 normalize(u128 packed)
{
    Vec v = (Vec)packed;
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return (u128)v;
}
static inline u128 withY(u128 v, f32 y)
{
    v2di lo;
    /* matching device: interleave X with the new Y. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), lo);
}
static inline u128 mulf(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v); }
static inline u128 sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)b); }

/* Free camera: moves the eye with the pad, turns and tilts the target around it, and prints both points. */
extern "C" void cameraKeeper_moveFreely(void *camera)
{
    /* matching device: the lane numbers are variables set at these points. */
    s32 zero = 0;
    Input &in = pads_states;
    u128 pos = cameraKeeper_getPosition(camera);
    u128 target = cameraKeeper_getTarget(camera);
    Matrix m = *SceneCamera_getMatrix(D_0064943C);
    m = inverse(m);
    s32 two = 2;
    u128 step = normalize(withY(sub(mulf(m.x, in.x), mulf(m.z, in.z)), 0.0f));
    s32 one = 1;
    at(pos, zero).set(at(pos, zero) + at(step, zero));
    at(pos, 2) = at(pos, two) + at(step, 2);
    if (pads_states.buttons & 0x400)
        at(pos, one) = at(pos, 1) + 1.0f;
    if (pads_states.buttons & 0x800)
        at(pos, one) = at(pos, 1) - 1.0f;
    if (in.turn != 0.0f) {
        f32 angle = D_006318A0 + 3.1415927f;
        if (in.turn >= 0.0f) {
            angle -= 0.02f;
            if (angle <= 0.0f) angle += 6.2831855f;
        } else {
            angle += 0.02f;
            if (angle >= 6.2831855f) angle -= 6.2831855f;
        }
        D_006318A0 = angle - 3.1415927f;
    }
    f32 sx = -sinf(D_006318A0) * 10.0f;
    f32 cz = -cosf(D_006318A0) * 10.0f;
    at(target, zero) = at(pos, zero) + sx;
    at(target, 1) = at(pos, 1);
    at(target, 2) = at(pos, 2) + cz;
    if (in.pitch != 0.0f) {
        D_006318A4 += in.pitch * 0.2f;
        if (D_006318A4 >= 22.0f) D_006318A4 = 22.0f;
        else if (D_006318A4 <= -22.0f) D_006318A4 = -22.0f;
    }
    at(target, 1) = at(pos, 1) - D_006318A4;
    cameraKeeper_setPosition(camera, pos);
    cameraKeeper_setTarget(camera, target);
    DebugText_moveTo(debugText_get(), 16, 400);
    char line[32];
    snprintf(line, 32, D_006C4000, (f32)at(pos, 0), (f32)at(pos, 1), (f32)at(pos, 2));
    DebugText_print(debugText_get(), line);
    DebugText_moveTo(debugText_get(), 16, 416);
    snprintf(line, 32, D_006C4000, (f32)at(target, 0), (f32)at(target, 1), (f32)at(target, 2));
    DebugText_print(debugText_get(), line);
}
