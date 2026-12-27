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
struct Actor {
    u8 pad[0x4B8];
    bool frozen;
};
struct Node {
    u8 pad[0x2C];
    void *transform;
    Vec4 position;
};
struct Point {
    Actor *actor;
    u8 pad4[0xC];
    Vec4 position;
    u8 pad20[0x10];
    bool started;
    Vec4 start;
};
struct Matrix { u128 row[4]; };

extern "C" {
extern const char D_0071C218[];
void _ZSt20__throw_out_of_rangePKc(const char *);
Matrix *RopeEntity_makeLineMatrix(Matrix *, void *);
u128 multiplyMatrixVector(Matrix *, u128);
u128 simd_withW(u128, f32);
}

struct Chain {
    u8 pad[0x260];
    Node **nodes, **nodesEnd, **nodesLimit;
    Point **points, **pointsEnd, **pointsLimit;

    u32 nodeCount() const { return nodesEnd - nodes; }
    u32 pointCount() const { return pointsEnd - points; }
    Node *&node(u32 i)
    {
        if (i >= nodeCount())
            _ZSt20__throw_out_of_rangePKc(D_0071C218);
        return nodes[i];
    }
    Point *&point(u32 i)
    {
        if (i >= pointCount())
            _ZSt20__throw_out_of_rangePKc(D_0071C218);
        return points[i];
    }
};

static inline Vec4 world(Node *node)
{
    Matrix m;
    RopeEntity_makeLineMatrix(&m, node->transform);
    Vec4 position = node->position;
    return Vec4(multiplyMatrixVector(&m, position.withW(1.0f).q));
}

static inline void setPosition(Point *point, const Vec4 &position)
{
    if (!point->actor->frozen) {
        Vec4 p = simd_withW(position.q, 1.0f);
        point->position = p;
        if (!point->started) {
            point->start = p;
            point->started = true;
        }
    }
}

/* Pulls the loose points of a thrown rope to the straight line of its segments, a tenth of the way in each frame. */
extern "C" void RopeEntity_easePointsToSegments(Chain *self)
{
    u32 count = self->nodeCount();
    for (u32 i = 0; i < count; ++i) {
        Vec4 target = world(self->node(i));
        Vec4 position = self->point(i)->position;
        position = position.withW(1.0f);
        position = position + (target - position) * 0.1f;
        setPosition(self->point(i), position);
    }
}
