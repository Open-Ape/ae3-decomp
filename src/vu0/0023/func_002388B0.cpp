/* Adds a cylinder shape to the world, with a record of its owner and top height. Names are inferred. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef unsigned int size_t;

/* matching device: vf0 supplies the constant (0, 0, 0, 1) vector. */
register v4sf unit asm("vf0");

struct Record {
    s32 owner;
    f32 top;
    Record(s32 o, f32 t) : owner(o), top(t) {}
};

struct Shapes {
    void *list;
    void *pool;
};

struct World {
    Shapes *shapes;
};

extern "C" {
f32 func_0044C3A8(u128) throw();
void *func_0036F1EC(void *) throw();
/* matching device: declared with a byte result, so the widening keeps the final call from being a tail call. */
u8 func_00244348(Shapes *, s32, u128, u128, f32, Record *, s32) throw();
}

inline void *operator new(size_t, void *pool) throw() { return func_0036F1EC(pool); }

static inline f32 Low(u128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 GetY(u128 v) { return Low((u128)__builtin_mips5900_prot3w((v4si)v)); }

static inline v4sf UnitY()
{
    v4sf v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline u128 Bits(v4sf v) { return (u128)v; }

extern "C" s32 func_002388B0(World *self, u128 center, u128 rotation, u128 size, s32 owner)
{
    Shapes *shapes = self->shapes;
    f32 top = GetY(center) + func_0044C3A8(size);
    v4sf axis = UnitY();
    u128 half = Bits(__builtin_mips5900_vmul(15, (v4sf)size, axis, axis));
    Record *record = new (shapes->pool) Record(owner, top);
    return func_00244348(shapes, 0xFF, Bits(__builtin_mips5900_vsub(15, (v4sf)center, (v4sf)half, (v4sf)half)),
                         Bits(__builtin_mips5900_vmulf(15, (v4sf)half, 2.0f, (v4sf)half)), Low(size), record, 0);
}
