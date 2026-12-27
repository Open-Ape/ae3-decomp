// DrawListTable_reset: resets a table of 35 entries (each a std::vector of 24-byte elements cleared with the GCC 3.2
// libstdc++ erase(begin(), end()) shape plus four fields), sets three state fields, then writes a small DMA/GIF
// packet (TEST_1 register) through the global render context.
// vector_copy_DrawListGroup = __copy(first, last, result, random_access_iterator_tag) out of line,
// vector_destroyRange_DrawListGroup = __destroy_aux(first, last, __false_type) out of line.
// RenderContext_beginFirstPacket / RenderContext_endFirstPacket open / close a packet in the context's buffer (screen_addDepthClear fills one).
// Q packs two 64-bit halves into a quadword with one pcpyld: EE GCC 3.2's __builtin_mips5900_pcpyld zero-extends
// variable operands (extra pcpyld $0) and hits an internal compiler error on constant ones. Q's parameter order
// (lo, hi) and the TEST_1 halves as locals set before the first quadword give retail's register allocation.
// The vector's own calls must be extern "C" with a separate q temporary: written nested, a1 is loaded before a0.
#include "common.h"
typedef int ptrdiff_t;

struct Elem { s32 w[6]; };

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};
template <typename _I>
inline ptrdiff_t operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }

typedef __normal_iterator<Elem *> iterator;
struct __false_type {};
struct random_access_iterator_tag {};

extern "C" {
Elem *vector_copy_DrawListGroup(Elem *first, Elem *last, Elem *result, random_access_iterator_tag) throw();
void vector_destroyRange_DrawListGroup(iterator first, iterator last, __false_type) throw();
void *screen_addDepthClear(void *);
}

inline iterator copy(iterator __first, iterator __last, iterator __result) {
    return iterator(vector_copy_DrawListGroup(__first.base(), __last.base(), __result.base(), random_access_iterator_tag()));
}
inline void _Destroy(iterator __first, iterator __last) { vector_destroyRange_DrawListGroup(__first, __last, __false_type()); }

struct vector {
    Elem *_M_start;
    Elem *_M_finish;
    Elem *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    iterator erase(iterator __first, iterator __last) {
        iterator __i(copy(__last, end(), __first));
        _Destroy(__i, end());
        _M_finish = _M_finish - (__last - __first);
        return __first;
    }
    void clear() { erase(begin(), end()); }
};

struct Entry {
    vector v;
    s32 c;
    f32 f;
    s32 e14;
    s32 e18;
    s32 pad;
};

struct Obj {
    Entry e[35];
    s32 f460;
};

static inline u128 Q(u64 lo, u64 hi) {
    u128 r;
    __asm__ __volatile__("pcpyld %0,%1,%2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

struct Pkt;
extern "C" {
u32 RenderContext_beginFirstPacket(Pkt *);
s32 RenderContext_endFirstPacket(Pkt *, void *);
}
struct Ctx { u8 pad[0x34]; Pkt *pkt; };
extern Ctx *renderContexts;

extern "C" void DrawListTable_reset(Obj *o) {
    s32 i;
    Pkt *pkt;
    u128 *p;

    for (i = 0; i < 35; i++) {
        Entry *e = &o->e[i];
        e->v.clear();
        e->c = 0;
        e->f = (f32)(35 - i) + 4000.0f;
        e->e14 = 13;
        e->e18 = 0;
    }
    pkt = renderContexts->pkt;
    o->e[34].e14 = 9;
    o->e[0].e14 = 15;
    o->f460 = -1;
    {
        void *q = (void *)RenderContext_beginFirstPacket(pkt);
        q = screen_addDepthClear(q);
        RenderContext_endFirstPacket(pkt, q);
    }
    p = (u128 *)RenderContext_beginFirstPacket(pkt);
    {
        u64 hi2 = 0x47, lo2 = 0x50002;          /* GS TEST_1 register address and value */
        p[0] = Q(0x10000002, 0x5000000211000000ULL); /* DMA cnt qwc 2; VIF FLUSH, DIRECT 2 */
        p[1] = Q(0x1000000000008001ULL, 0xE);        /* GIF tag nloop 1 eop, A+D */
        p[2] = Q(lo2, hi2);
    }
    RenderContext_endFirstPacket(pkt, p + 3);
}
