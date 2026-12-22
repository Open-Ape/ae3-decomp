/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Name {
    s128 q[2];
    Name &operator=(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; return *this; }
};

struct Vec {
    s128 q;
    Vec(f32 x, f32 y, f32 z, f32 w)
    {
        s128 xy = m2c_ee_ppacw_bits(y, x);
        s128 zw = m2c_ee_ppacw_bits(w, z);
        q = m2c_ee_ppacw(zw, xy);
    }
};

/* Layout inferred from this initializer and from the insertion in func_005425D8. */
struct Node {
    Name name;
    v4sf center, extent;
    u8 points[6][16];
    u8 padA0[0x10];
    s32 kind, fieldB4;
    Node *next;
    s32 priority;
};

extern "C" s32 func_002BD2A0(const Name &, const Vec &, const Vec &, const Vec &, u16);

static inline v4sf setW(v4sf v, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, v);
    return (v4sf)m2c_ee_pcpyld(m2c_ee_prot3w(zw), (s128)v);
}

/* Fills a node whose box has the opposite corners a and b. */
extern "C" void func_00542B10(Node *self, const Name &name, s32 kind, s32 priority, s128 a, s128 b)
{
    /* matching device: the array of six points has an empty constructor loop. */
    for (s32 i = 5; i != -1; --i) {}
    self->name = name;
    v4sf halfA = __builtin_mips5900_vmulf(15, (v4sf)a, 0.5f, halfA);
    v4sf halfB = __builtin_mips5900_vmulf(15, (v4sf)b, 0.5f, halfB);
    v4sf center = setW(__builtin_mips5900_vadd(15, halfA, halfB, halfB), 1.0f);
    self->center = center;
    v4sf offset = __builtin_mips5900_vsub(15, center, (v4sf)b, (v4sf)b);
    v4sf extent;
    self->extent = __builtin_mips5900_vabs(7, offset, extent);
    self->kind = kind;
    self->fieldB4 = 0;
    self->next = 0;
    self->priority = priority;
    func_002BD2A0(name, Vec(0.0f, 0.0f, 0.0f, 1.0f), Vec(0.0f, 0.0f, 1.0f, 1.0f), Vec(0.0f, -1.0f, 0.0f, 0.0f),
                  priority);
}
