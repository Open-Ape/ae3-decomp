/* matching device: -mvu0-use-vf1-vf31 for the distance and matrix calculations. */
#include "common.h"
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: homogeneous origin. */
register Vec unit asm("vf0");
union Matrix { s128 row[4]; Vec v[4]; };

struct Name { Words lo, hi; };
struct Entry {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual s32 fetch(Words, Matrix *) = 0;
};
struct Model { u8 pad[0x30]; u8 active; };
struct Self {
    u8 pad[0x10]; Name name;
    Vec pos;
    u8 pad40[0xE0]; u8 a;
    u8 pad121[7]; u8 b;
    u8 pad129[0x97]; u8 extra;
    u8 pad1C1[15]; Name key, part;
    u8 pad210[0x30]; u8 guard;
    u8 pad241[0x13]; u8 last;
    u8 pad255[15]; u8 current;
    u8 pad265[7]; Model *model;
    u8 pad270[0x48]; u8 f0, f1;
    u8 pad2BA[0x16]; Words base;
    u8 pad2E0[0x60]; u8 transform[0x7C];
    Model *other, *third;
    void *parent;
    u8 pad3C8[0x88]; u8 mode;
    u8 pad451[8]; u8 enabled;
    u8 pad45A[2]; u8 state[0x1C];
    u8 hidden;
};
extern const char D_00716BD0[], D_00716BE0[];
extern s32 D_0064991C;
extern s8 D_0072C6C8;
extern u8 D_0072C6E0[];
extern "C" {
void func_005C86B8(Self *);
void func_0035AB88(Name *, const char *);
s32 func_0037DFD8(void *, Name *);
Matrix *func_0037A1CC(void *);
Matrix *func_0037FF04(void *);
Entry *func_0020B150(const Name *);
/* matching device: the argument is a name record here; the definition takes its characters. */
Words func_0035A17C(Name *);
s32 func_00267F8C(void *, Matrix *);
Words func_0037A948();
void func_00379150(Words, Words, Words);
void func_00285774(s32, Vec, Self *, s32, f32);
void *func_00268A50(void *);
s32 func_002460A0(void *, Self *);
void *func_002689F8(void *);
s32 func_00285C44(void *, Self *, s32, s32);
s32 func_0037A7AC();
void func_00285C7C(void *, s32);
void func_002478EC(void *);
void func_00248AF4(void *, s32);
void func_00248B10(void *, s32);
void func_00247C1C(void *, Matrix *, Words, s32);
void func_00441F40(Matrix *);
/* matching device: declared without its result, which is unused here. */
void func_00441F70(Matrix *, Matrix *, Matrix *);
Vec func_0044BD3C(f32, f32, f32, f32);

static inline s32 emptyHalf(Words value)
{
    Words eq = __builtin_mips5900_pceqw(value, (Words)(s128)0);
    s32 result;
    /* matching device: narrow all four equality results into a single flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

static inline void scale(Matrix &copy, Matrix &m, Vec s)
{
    Vec x = __builtin_mips5900_vsub(14, s, s, s);
    Vec y = __builtin_mips5900_vsub(13, s, s, s);
    Vec z = __builtin_mips5900_vsub(11, s, s, s);
    Vec w = unit;
    m.v[0] = x;
    m.v[1] = y;
    m.v[2] = z;
    m.v[3] = w;
    copy.v[0] = m.v[0];
    copy.v[1] = m.v[1];
    copy.v[2] = m.v[2];
    copy.v[3] = m.v[3];
}

/* matching device: the two half packs are asm ppacw so they keep their order. */
static inline Words MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline Vec originRows(const Matrix &m, Vec p)
{
    /* matching device: hold the four rows in the registers used by the original. */
    register Vec x asm("vf6") = m.v[0];
    register Vec y asm("vf3") = m.v[1];
    register Vec z asm("vf4") = m.v[2];
    register Vec w asm("vf5") = m.v[3];
    Vec t, u;
    t = __builtin_mips5900_vmulbc(15, x, p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, y, p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, z, p, 4, t);
    u = __builtin_mips5900_vmaddbc(15, t, w, p, 8, t);
    return u;
}
static inline Vec origin(Matrix &m)
{
    Vec a = __builtin_mips5900_vmulbc(15, m.v[0], unit, 1, m.v[0]);
    a = __builtin_mips5900_vmaddbc(15, a, m.v[1], unit, 2, m.v[1]);
    a = __builtin_mips5900_vmaddbc(15, a, m.v[2], unit, 4, m.v[2]);
    return __builtin_mips5900_vmaddbc(15, a, m.v[3], unit, 8, m.v[3]);
}

static inline s32 equalHalf(Words a, Words b)
{
    Words eq = __builtin_mips5900_pceqw(a, b);
    s32 result;
    /* matching device: narrow all four equality results into a single flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}
static inline bool named(Self *p, const Name &b)
{
    bool result = false;
    if (equalHalf(p->name.lo, b.lo)) result = equalHalf(p->name.hi, b.hi);
    return result;
}
static inline bool keyless(Self *p)
{
    bool result = false;
    if (emptyHalf(p->key.lo)) result = emptyHalf(p->key.hi);
    return result;
}
static inline bool blocked(Self *p)
{
    if (p->b == 1 && p->a == 1) return true;
    return false;
}
static inline bool otherName(Self *p, const Name &b) { return !named(p, b); }
static inline f32 xcoord(Words v)
{
    f32 x;
    /* matching device: extract the low word of the packed position. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline bool leftOf(Words a, Words b)
{
    f32 y = xcoord(b);
    f32 x = xcoord(a);
    if (y > x) return true;
    return false;
}
void func_005C7998(Self *p)
{
    Name unused, name;
    Matrix m, from, zero, scratch;
    p->f0 = p->f1 = 0;
    p->last = p->current;
    if (!p->hidden) func_005C86B8(p);
    func_0035AB88(&name, D_00716BD0);
    if (func_0037DFD8(p->state, &name))
        p->hidden = 1;
    if (p->enabled && !p->hidden) {
        func_0035AB88(&name, D_00716BE0);
        if (named(p, name)) {
            Words target = func_0037A948();
            if (leftOf(p->base, target) && !blocked(p)) {
                Vec offset = (Vec)MakeVec4(10,0,0,0);
                func_00285774(4, (Vec)__builtin_mips5900_vadd(15,p->pos,offset,p->pos), p, 0, 4);
            }
        } else {
            s32 alarm = 0;
            if (!blocked(p)) {
                if (!p->guard)
                    alarm = 1;
                else {
                    if (!p->last) {
                        if (D_0064991C == 5) alarm = 1;
                    } else
                        alarm = 0;
                }
            }
            if (alarm) {
                f32 height = 0;
                if (p->extra) height = 7;
                Vec offset = (Vec)MakeVec4(0, height, 0, 0);
                func_00285774(4, (Vec)__builtin_mips5900_vadd(15,p->pos,offset,p->pos), p, 0, 10);
            }
        }
    }
    if (!p->parent) {
        func_00441F40(&m);
        const Name *key = &p->key;
        if (keyless(p)) {
            Matrix *other = func_0037A1CC(p->transform);
            func_00441F70(&m, func_0037A1CC(&p->base), other);
        } else {
            Entry *entry = func_0020B150(key);
            if (entry) {
                func_00441F40(&from);
                /* matching device: the call returns a word and only its low byte is tested. */
                if ((u8)entry->fetch(func_0035A17C(&p->part), &from))
                    func_00441F70(&m, &from, func_0037A1CC(p->transform));
                else {
                    func_00441F40(&scratch);
                    scale(zero, scratch, func_0044BD3C(0, 0, 0, 0));
                    m.v[0] = zero.v[0];
                    m.v[1] = zero.v[1];
                    m.v[2] = zero.v[2];
                    m.v[3] = zero.v[3];
                }
            }
        }
        func_00267F8C(p->model, &m);
        if (p->other) func_00267F8C(p->other, &m);
        if (p->third) func_00267F8C(p->third, &m);
        Words pos = (Words)originRows(m, unit);
        Words color = MakeVec4(1, 0, 0, 1);
        p->pos = (Vec)pos;
        func_00379150(func_0037A948(), pos, color);
    } else {
        func_00441F40(&scratch);
        Matrix *other = func_0037A1CC(p->transform);
        func_00441F70(&scratch, func_0037FF04(p->parent), other);
        func_00267F8C(p->model, &scratch);
        if (p->other) func_00267F8C(p->other, &scratch);
        p->pos = origin(scratch);
    }
    if (!p->hidden) p->model->active = p->mode != 1;
    else p->model->active = 0;
    if (p->other) {
        if (!p->hidden) p->other->active = p->mode != 1;
        else p->other->active = 0;
    }
    if (!p->mode && !p->hidden) {
        func_0035AB88(&name, D_00716BE0);
        if (otherName(p, name)) {
            func_002460A0(func_00268A50(p->model), p);
            if (p->enabled)
                func_00285C44(func_002689F8(p->model), p, -1, 0);
        }
        if (p->extra) {
            if (p->other) func_002460A0(func_00268A50(p->other), p);
            if (p->third) {
                func_002460A0(func_00268A50(p->third), p);
                func_00285C44(func_002689F8(p->third), p, -1, 0);
            }
        }
        if (p->other) {
            func_002460A0(func_00268A50(p->other), p);
            if (!blocked(p)) {
                if (p->enabled) func_00285C44(func_002689F8(p->other), p, -1, 0);
                if (func_0037A7AC() && p->enabled) func_00285C7C(func_002689F8(p->other), -1);
            }
        }
    }
    if (func_0037A7AC()) {
        if (!D_0072C6C8) {
            func_002478EC(D_0072C6E0);
            D_0072C6C8 = 1;
        }
        u8 *log = D_0072C6E0;
        func_00248AF4(log, 1);
        func_00248B10(log, 1);
        Words color = p->last ? MakeVec4(1,0,0,1) : MakeVec4(0,0,1,1);
        func_00247C1C(log, func_0037A1CC(&p->base), color, 0);
    }
}
}
