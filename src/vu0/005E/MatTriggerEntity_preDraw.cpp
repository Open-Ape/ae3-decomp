// MatTriggerEntity_preDraw: per-frame step of a marker attached to a named object. Looks the object up, copies its
// world matrix to both models (or a zero scale when it is gone), registers the box or sphere, and draws the debug
// box. Names are inferred from use.
/* matching device: -mvu0-use-vf1-vf31 for the distance and matrix calculations. */
#include "game/entity/MatTriggerEntity.h"
#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: homogeneous origin. */
register Vec unit asm("vf0");
struct Matrix;
extern "C" void func_00441F40(Matrix *) throw();
struct Matrix { s128 row[4]; Matrix() throw(); };
inline Matrix::Matrix() throw() { func_00441F40(this); }

struct Name { s128 lo, hi; };
extern s8 D_0072C6C8;
extern u8 D_0072C6E0[];
extern "C" {
Entity *entities_find_0020B150(const Name *);
Words func_0035A17C(Name *);
s32 func_00267F8C(void *, const Matrix &);
Words func_0037A948();
void func_00379150(Words, Words, Words);
void func_0028572C(s32, Vec, const Matrix &, Words, MatTriggerEntity *, s32);
void func_00285774(s32, Vec, f32, MatTriggerEntity *, s32);
void *func_00268A50(void *);
s32 func_002460A0(void *, MatTriggerEntity *);
void *func_002689F8(void *);
s32 func_00285C44(void *, MatTriggerEntity *, s32, s32);
s32 isDebugDisplayOn();
void func_00285C7C(void *, s32);
void func_002478EC(void *);
void func_00248AF4(void *, s32);
void func_00248B10(void *, s32);
void func_00247C1C(void *, const Matrix &, Words, s32);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
Vec func_0044BD3C(f32, f32, f32, f32);

static inline bool findMatrix(Entity *object, u128 point, Matrix *out) { return object->getMatrix(point, out); }

static inline Matrix scaling3(f32 x, f32 y, f32 z)
{
    Matrix m;
    Vec d = func_0044BD3C(x, y, z, 0.0f);
    m.row[0] = (s128)__builtin_mips5900_vsub(14, d, d, d);
    m.row[1] = (s128)__builtin_mips5900_vsub(13, d, d, d);
    m.row[2] = (s128)__builtin_mips5900_vsub(11, d, d, d);
    m.row[3] = (s128)unit;
    return Matrix(m);
}

static inline Matrix identity()
{
    Matrix m;
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[3] = w;
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    return Matrix(m);
}

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline Words MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the scalar pairs before joining them into one vector. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline void attach(MatTriggerEntity *p, const Matrix &world)
{
    if (p->model)
        func_00267F8C(p->model, world);
    if (p->secondModel)
        func_00267F8C(p->secondModel, world);
}

static inline Vec origin(const Matrix &m)
{
    Vec a = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], unit, 1, (Vec)m.row[0]);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[1], unit, 2, (Vec)m.row[1]);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[2], unit, 4, (Vec)m.row[2]);
    return __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[3], unit, 8, (Vec)m.row[3]);
}

static inline s32 isZero(const s128 &value)
{
    s128 halves = m2c_ee_ppach(0, m2c_ee_pceqw(value, 0));
    s64 differs;
    /* matching device: invert the packed comparison flags as one doubleword. */
    asm("nor %0,$0,%1" : "=r"(differs) : "r"(halves));
    /* matching device: the 64-bit test and the 32-bit result share t7, so no narrowing move appears between them. */
    register s64 equal asm("t7") = (u64)differs < 1;
    register s32 result asm("t7");
    s32 same = result;
    return same;
}
static inline bool hasNoKey(const MatTriggerEntity *p)
{
    s32 first = isZero(p->parent.lo);
    bool r = false;
    if (first) r = isZero(p->parent.hi);
    return r;
}
void MatTriggerEntity_preDraw(MatTriggerEntity *p)
{
    p->trigger.on = p->trigger.next;
    /* matching device: written as a byte, the store stays before the test. */
    *(u8 *)&p->touched = 0;
    const Name *key = (const Name *)&p->parent;
    if (!hasNoKey(p)) {
        Entity *entry = entities_find_0020B150(key);
        if (entry) {
            Matrix m;
            if (findMatrix(entry, (u128)func_0035A17C((Name *)&p->parentPoint), &m)) {
                Matrix world((const Matrix &)m);
                attach(p, world);
                Vec pos = origin(world);
                /* matching device: the previous position is held in vf3. */
                register Vec old asm("vf3") = p->position;
                old = __builtin_mips5900_vsub(15, pos, old, old);
                p->movement = old;
                p->position = pos;
                /* matching device: the color is held in s0 across the direction call. */
                register Words color asm("s0") = MakeVec4(1, 0, 0, 1);
                asm("" : "+r"(color));
                func_00379150((Words)pos, func_0037A948(), color);
            } else {
                Matrix world(scaling3(0.0f, 0.0f, 0.0f));
                attach(p, world);
            }
        }
    }
    if (p->box)
        func_0028572C(1, p->position, identity(), (Words)p->boxSize, p, 0);
    else
        func_00285774(1, p->position, 4.0f, p, 0);
    func_002460A0(func_00268A50(p->model), p);
    func_00285C44(func_002689F8(p->model), p, -1, 0);
    func_002460A0(func_00268A50(p->secondModel), p);
    func_00285C44(func_002689F8(p->secondModel), p, -1, 0);
    if (isDebugDisplayOn()) {
        func_00285C7C(func_002689F8(p->model), -1);
        func_00285C7C(func_002689F8(p->secondModel), -1);
        if (!D_0072C6C8) {
            func_002478EC(D_0072C6E0);
            D_0072C6C8 = 1;
        }
        u8 *renderer = D_0072C6E0;
        func_00248AF4(renderer, 1);
        func_00248B10(renderer, 1);
        Words color;
        if (p->trigger.on)
            color = MakeVec4(1, 0, 0, 1);
        else
            color = MakeVec4(0, 0, 1, 1);
        func_00247C1C(renderer, *(const Matrix *)p->matrix * scaling3(20.0f, 20.0f, 20.0f), color, 0);
    }
}
}
