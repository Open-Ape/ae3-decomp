/* Static initialisation and destruction of this unit's globals (the compiler's (initialize, priority) entry): an
   empty vector of 0x80-byte polymorphic items and a matrix with -1 on its diagonal. Names are inferred. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Vec4 { u128 q; };
struct Matrix { Vec4 row[4]; };

struct Item;
struct ItemVtable {
    void *slot[9];
    void (*destroy)(Item *);
};
struct Item {
    ItemVtable *vtable;
    u8 pad4[0x7C];
};

/* The library's empty allocator object; the temporary only takes up stack space. */
struct Allocator {
    Allocator() {}
    Allocator(const Allocator &) {}
};
struct ItemVector { Item *first, *last, *limit; };

extern "C" {
extern ItemVector D_006490D8;
extern Matrix D_0073B9F0;
void func_004FEBA8(Item *, s32);
void func_0044D264(Matrix *, Vec4, Vec4, Vec4, Vec4);
void func_00245A58(s32 init, s32 priority);
}

static inline void construct(ItemVector &v, const Allocator & = Allocator())
{
    v.first = 0;
    v.last = 0;
    v.limit = 0;
}

static inline void destroy(ItemVector &v)
{
    for (Item *p = v.first, *end = v.last; p != end; ++p)
        p->vtable->destroy(p);
    func_004FEBA8(v.first, v.limit - v.first);
}

/* matching device: pack two scalars into the low words. */
static inline v4si pack(f32 a, f32 b)
{
    v4si r;
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(b), "r"(a));
    return r;
}

/* matching device: the extra uses of one scalar raise its priority, so that it gets t7. */
static inline v4si pack(f32 a, f32 b, f32 favored)
{
    v4si r;
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(b), "r"(a), "r"(favored), "r"(favored));
    return r;
}

static inline Vec4 join(v4si xy, v4si zw)
{
    Vec4 v;
    v.q = (u128)__builtin_mips5900_ppacw(zw, xy);
    return v;
}

void func_00245A58(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        /* matching device: the constants and pairs are written in the order that schedules as retail. */
        f32 minus = -1.0f;
        f32 one = 1.0f;
        construct(D_006490D8);
        f32 zero = 0.0f;
        v4si minusZero = pack(minus, zero, minus);
        v4si zeroMinus = pack(zero, minus, minus);
        v4si zeroOne = pack(zero, one);
        v4si zeros = pack(zero, zero);
        Vec4 y = join(zeroMinus, zeros);
        Vec4 z = join(zeros, minusZero);
        Vec4 x = join(minusZero, zeros);
        Vec4 w = join(zeros, zeroOne);
        func_0044D264(&D_0073B9F0, x, y, z, w);
    }
    if (((priority ^ 0xFFFF) | init) == 0)
        destroy(D_006490D8);
}
