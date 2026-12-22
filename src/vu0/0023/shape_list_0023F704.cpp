#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

struct Vec4 { u128 q; };
struct Matrix { Vec4 row[4]; };
struct Name { Vec4 q[2]; };
struct Shape {
    Name bone, name;
    Matrix matrix;
    s32 type, id;
    s32 pad88[2];
};
struct ShapeSet { u8 pad0[0x28]; Shape *first, *last; };
struct Entry { s32 unk0; ShapeSet *set; };
struct Table { u8 pad0[0x14]; Entry **entries; };
struct Range { Vec4 low, high; };
struct Bounds { Vec4 sphere, low, high; };
struct Model { u8 pad0[0x32]; u8 bounded; u8 pad33[0x8D]; Bounds bounds; };

extern "C" {
void *func_002689F8(Model *);
void *func_00268AA4(Model *);
s32 func_002859A4(void *, s32, const Name *, const Name *, const Matrix *);
s32 func_00285AA8(void *, s32, const Name *, const Name *, u128);
s32 func_00285B68(void *, s32, const Name *, const Name *, const Matrix *);
s32 func_00256384(void *, const Name *, const Name *, const Matrix *);
void func_0023ED80(Bounds *);
s32 func_0023F704(Table **, s32, Model *);
}

/* matching device: single packing and move instructions the compiler has no float form for. */
static inline v4si pack(f32 a, f32 b)
{
    v4si r;
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(b), "r"(a));
    return r;
}
static inline u128 makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy = pack(x, y);
    v4si zw = pack(z, w);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}
static inline f32 getX(u128 v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline u128 setW(u128 v, f32 w)
{
    v4si t;
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (u128)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}
static inline f32 length(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(getX(Q(d)));
}
static inline v4sf transform(v4sf r0, v4sf r1, v4sf r2, v4sf r3, v4sf v)
{
    v4sf t = __builtin_mips5900_vmulbc(15, r0, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, r1, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, r2, v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, r3, v, 8, t);
}

static inline void addBox(Model *model, const Shape *s)
{
    void *list = func_002689F8(model);
    const Matrix *matrix = &s->matrix;
    const Name *name = &s->name;
    func_002859A4(list, s->id, &s->bone, name, matrix);
}
static inline void addShape(Model *model, const Shape *s)
{
    void *list = func_002689F8(model);
    const Matrix *matrix = &s->matrix;
    const Name *name = &s->name;
    func_00285B68(list, s->id, &s->bone, name, matrix);
}
static inline void addPart(Model *model, const Shape *s)
{
    void *list = func_00268AA4(model);
    const Matrix *matrix = &s->matrix;
    const Name *name = &s->name;
    func_00256384(list, &s->bone, name, matrix);
}

/* Adds every shape of one set to the model: box, sphere, two others, or the model bounds. */
s32 func_0023F704(Table **self, s32 index, Model *model)
{
    if (index < 0) return 0;
    ShapeSet *set = (*self)->entries[index]->set;
    Shape *s = set->first;
    s32 value; /* matching device: one variable holds the end address, then the type. */
    void *list;
    for (;;) {
        value = (s32)set->last;
        if ((s32)s == value) return 1;
        value = s->type;
        switch (value) {
        case 0:
            addBox(model, s);
            break;
        case 1:
            list = func_002689F8(model);
            func_00285AA8(list, s->id, &s->bone, &s->name,
                          setW(s->matrix.row[3].q, length(F(s->matrix.row[0].q))));
            break;
        case 2:
            addShape(model, s);
            break;
        case 3:
            addPart(model, s);
            break;
        case 4: {
            Range box;
            u128 a = makeVec4(-0.5f, -0.5f, -0.5f, 1.0f);
            u128 b = makeVec4(0.5f, 0.5f, 0.5f, 1.0f);
            v4sf lo = transform(F(s->matrix.row[0].q), F(s->matrix.row[1].q), F(s->matrix.row[2].q), F(s->matrix.row[3].q), F(a));
            v4sf hi = transform(F(s->matrix.row[0].q), F(s->matrix.row[1].q), F(s->matrix.row[2].q), F(s->matrix.row[3].q), F(b));
            box.high.q = Q(hi);
            box.low.q = Q(lo);
            model->bounds.high = box.high;
            model->bounds.low = box.low;
            func_0023ED80(&model->bounds);
            model->bounded = 1;
            break;
        }
        }
        ++s;
    }
}
