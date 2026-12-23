// func_00310730: looks up two joints of the model, finds the objects around the point halfway between them and calls
// each object found with that point.
#include "common.h"

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the origin of a joint. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* matching device: writing the stack copy through a union keeps it apart from the other quadword accesses. */
union Half { char text[16]; s128 q; };
struct Name {
    s128 lo, hi;
    Name(const Name &o) { ((Half *)&lo)->q = o.lo; ((Half *)&hi)->q = o.hi; }
};
struct Matrix { s128 r[4]; };

struct State {
    u8 pad[4];
    void *owner;
    u8 pad8[12];
    void *model;
};

struct Object {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void apply(void *owner, s32 kind, s32 part, Vec point) throw();
};

struct Hit {
    Object *object;
    s32 part;
};
/* matching device: the destructor call does not throw, so no cleanup region is made. */
extern "C" void func_0044BE94(struct HitList *) throw();
struct HitList {
    Hit *items;
    s32 count;
    u8 active;
    ~HitList() { func_0044BE94(this); }
};

extern "C" {
extern const Name D_00706360, D_00706380;
Matrix func_00277E6C(void *, const Name &) throw();
void func_0028552C(HitList *, Vec, f32, void *, s32) throw();
}

static inline Vec operator*(const Matrix &m, Vec p)
{
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, (Vec)m.r[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[2], p, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[3], p, 8, o);
    return o;
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec scale(Vec a, f32 f)
{
    return __builtin_mips5900_vmulf(15, a, f, a);
}

extern "C" void func_00310730(State *self)
{
    Matrix m;
    Name name = D_00706360;
    new (&m) Matrix(func_00277E6C(self->model, name));

    s128 lo = D_00706380.lo;
    s128 hi = D_00706380.hi;
    /* matching device: load both halves of the second name before storing them. */
    asm("" : "+r"(lo), "+r"(hi));
    ((Half *)&name.lo)->q = lo;
    ((Half *)&name.hi)->q = hi;

    /* The first joint's origin, m * unit. */
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, (Vec)m.r[0], unit, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[1], unit, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[2], unit, 4, t);
    Vec last = (Vec)m.r[3];
    /* matching device: finish the first point after the name copy has been stored. */
    asm("" : "+j"(last) : "m"(name.lo));
    o = __builtin_mips5900_vmaddbc(15, t, last, unit, 8, o);
    s128 first;
    /* matching device: hold the first point as a quadword and keep it out of the last row's register. */
    asm("" : "=r"(first) : "0"(o), "j"(last));

    new (&m) Matrix(func_00277E6C(self->model, name));
    Vec second = m * unit;
    Vec middle = scale(add(second, (Vec)first), 0.5f);

    HitList list;
    func_0028552C(&list, middle, 3.0f, self->owner, 1);
    for (s32 i = 0; i < list.count; ++i)
        list.items[i].object->apply(self->owner, 0, list.items[i].part, middle);
}
