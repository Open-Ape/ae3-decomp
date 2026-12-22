/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4 withW(f32 w) const
    {
        Words t;
        /* matching device: replace the last lane with a packed word interleave. */
        asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(q));
        t = __builtin_mips5900_prot3w(t);
        return Vec4((u128)__builtin_mips5900_pcpyld((Pair)t, (Pair)q));
    }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vsub(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    v4sf o;
    o = __builtin_mips5900_vmulf(15, (v4sf)a.q, s, o);
    return Vec4((u128)o);
}

/* Layouts inferred from the calls and field accesses. Names are guesses. */
struct Node {
    u8 pad[0x2C];
    void *transform;
    Vec4 position;
};
struct Matrix { u128 row[4]; };
struct Chain;

extern "C" {
u32 func_0060DFA0(Chain *, f32);
void func_0060DFF0(void *, u32);
Matrix *func_0060C088(Matrix *, void *);
u128 func_00468E24(Matrix *, u128);
}

struct Chain {
    u8 pad[0x1F0];
    Vec4 end;
    u8 pad200[0x60];
    Node **nodes, **nodesEnd;
    u8 pad268[0x10];
    f32 spacing;

    u32 nodeCount() const { return nodesEnd - nodes; }
    Node *&node(u32 i)
    {
        func_0060DFF0(&nodes, i);
        return nodes[i];
    }
};

static inline f32 truncate(f32 v)
{
    f32 r;
    /* matching device: truncate inside the FPU, without a trip through a general register. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(v));
    return r;
}

static inline Vec4 world(Node *node)
{
    Matrix m;
    func_0060C088(&m, node->transform);
    Vec4 position = node->position;
    return Vec4(func_00468E24(&m, position.withW(1.0f).q));
}

extern "C" u128 func_0060E57C(Chain *self, f32 distance)
{
    u32 index = func_0060DFA0(self, distance);
    u32 next = index + 1;
    Vec4 a = world(self->node(index));
    Vec4 b;
    if (next < self->nodeCount())
        b = world(self->node(next));
    else
        b = self->end;
    f32 t = distance - truncate(distance / self->spacing) * self->spacing;
    t = t / self->spacing;
    return (a * (1.0f - t) + b * t).q;
}
