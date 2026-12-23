#include "game/entity/ScalesEntity.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: use the fixed VU basis vector. */
register Vec unit asm("vf0");

struct Matrix {
    u128 row[4];
    Matrix() {}
};

/* Row types differ so that each copy keeps the store order of its constructor. */
struct TranslationRows {
    Words x;
    Pair y;
    Words z;
    Vec w;
    TranslationRows() {}
    TranslationRows(const TranslationRows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    operator const Matrix &() const { return *(const Matrix *)this; }
};

struct VectorRows {
    Vec x, y, z, w;
    VectorRows() {}
    VectorRows(const VectorRows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    operator const Matrix &() const { return *(const Matrix *)this; }
};

union RowValue { u128 q; Vec v; };
struct UnionRows {
    RowValue row[4];
    UnionRows() {}
    UnionRows(const UnionRows &m)
    {
        row[0].v = m.row[0].v;
        row[1].v = m.row[1].v;
        row[2].v = m.row[2].v;
        row[3].v = m.row[3].v;
    }
};

struct Model { u8 pad[0x30]; u8 active; u8 gap[0xCB]; void *data; };

extern "C" {
void Timer_advance(f32 *, f32);
Matrix *func_0037A0B8(void *);
s32 func_00267F8C(Model *, Matrix *);
f32 Timer_get(f32 *);
void func_0023C898(void *, f32);
void *func_00268A50(Model *);
s32 func_002460A0(void *, ScalesEntity *);
void *func_002689F8(Model *);
s32 func_00285C44(void *, ScalesEntity *, s32, s32);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359F44(Matrix *, const Matrix *);
Matrix *func_0047DAE4(Matrix *, u128);
Matrix *func_00359E74(Matrix *, u128);
void func_002906C8(Matrix *, void *, ScalesEntity *);
void func_0028572C(s32, u128, const Matrix *, u128, ScalesEntity *, s32);
void EntityStateMachine_preDraw(void *);
}

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack each pair of scalar lanes separately. */
    Words xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline u128 WithUpper(f32 x, f32 y, u128 zw)
{
    Words xy;
    /* matching device: pack the two scalar lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw((Words)zw, xy);
}

static inline TranslationRows Translate(u128 t)
{
    TranslationRows m;
    func_00441F40((Matrix *)&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, zero);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = r1;
    m.z = r2;
    return TranslationRows(m);
}

static inline Matrix Move(u128 t)
{
    Matrix m;
    func_00441F40(&m);
    return Matrix(*func_0047DAE4(&m, t));
}

static inline UnionRows MoveRows(u128 t)
{
    Matrix m;
    /* matching device: a separate copy of the offset keeps its register priority. */
    __asm__("" : "+r"(t));
    func_00441F40(&m);
    return UnionRows(*(const UnionRows *)func_0047DAE4(&m, t));
}

static inline Matrix Rotate(u128 t)
{
    Matrix m;
    func_00441F40(&m);
    return Matrix(*func_00359E74(&m, t));
}

static inline void Multiply(Matrix &out, const Matrix &a, const Matrix &b)
{
    func_00441F40(&out);
    func_00441F70(&out, &a, &b);
}

static inline VectorRows Scale(u128 t)
{
    VectorRows m;
    func_00441F40((Matrix *)&m);
    Vec s = (Vec)t;
    Vec z = __builtin_mips5900_vsub(11, s, s, s);
    Vec x = __builtin_mips5900_vsub(14, s, s, s);
    s = __builtin_mips5900_vsub(13, s, s, s);
    Vec one = unit;
    m.x = x;
    m.y = s;
    m.z = z;
    m.w = one;
    return VectorRows(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

static inline u128 operator*(const UnionRows &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, m.row[0].v, v, 1, m.row[0].v);
    a = __builtin_mips5900_vmaddbc(15, a, m.row[1].v, v, 2, m.row[1].v);
    a = __builtin_mips5900_vmaddbc(15, a, m.row[2].v, v, 4, m.row[2].v);
    return (u128)__builtin_mips5900_vmaddbc(15, a, m.row[3].v, v, 8, m.row[3].v);
}

static inline u128 Add(u128 a, u128 b)
{
    Vec r;
    return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, r);
}

static inline u128 Mul(u128 a, u128 b)
{
    Vec r;
    return (u128)__builtin_mips5900_vmul(15, (Vec)a, (Vec)b, r);
}

extern "C" void ScalesEntity_preDraw(ScalesEntity *p)
{
    if (!p->touched)
        Timer_advance(&p->freeTime, 1.0f);
    else
        p->freeTime = 0;
    p->touched = 0;
    p->trigger.on = p->trigger.next;
    func_00267F8C(p->model, func_0037A0B8((u128 *)&p->transform.position));
    p->model->active = 1;
    void *data = p->model->data;
    func_0023C898(data, Timer_get(&p->animationTime));
    func_002460A0(func_00268A50(p->model), p);
    func_00285C44(func_002689F8(p->model), p, -1, 0);
    if (p->collision) {
        Matrix previous, world, copy;
        func_00441F40(&world);
        const Matrix *inverse = func_00359F44(&world, (Matrix *)p->world);
        previous = *inverse;
        u128 pair;
        /* matching device: the unused third input keeps this pair after the inverse call. */
        __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(1.0f), "r"(0.0f), "r"(inverse));
        u128 up = WithUpper(0, 5.0f, pair);
        Multiply(world, Translate((u128 &)p->transform.position) * Translate(up) * Move(WithUpper(0, p->height, pair)) *
                            Rotate((u128 &)p->transform.rotation),
                 Scale((u128 &)p->transform.scale));
        *(Matrix *)p->world = world;
        copy = world;
        *(Matrix *)p->movement = *(Matrix *)p->world * previous;
        *(Matrix *)p->base = Translate((u128 &)p->transform.position) * Rotate((u128 &)p->transform.rotation) *
                              Scale((u128 &)p->transform.scale);
        func_002906C8(&copy, p->collision, p);
        u128 box = Mul((u128 &)p->transform.scale, MakeVec4(0.8f, 1.0f, 0.8f, 1.0f));
        const Matrix &rotation = Rotate((u128 &)p->transform.rotation);
        func_0028572C(1, Add(Add((u128 &)p->transform.position, MoveRows(WithUpper(0, p->height, pair)) * unit), up),
                      &rotation, box, p, 100);
    }
    EntityStateMachine_preDraw(p->states);
}
