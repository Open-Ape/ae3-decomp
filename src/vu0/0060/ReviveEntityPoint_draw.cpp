/* matching device: -mvu0-use-vf1-vf31 keeps the position and offset in the VU. */
/* The draw calls suggest a matrix display with a line to each linked node. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by DbgDraw_construct on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

/* matching device: keep the final call inside a destructor scope. */
struct Scope {
    ~Scope() {}
};

/* matching device: form color pairs in general registers. */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* matching device: pack the upper color pair in t7 before reusing it. */
static inline v4si Vec4T7(f32 x, f32 y, f32 z, f32 w)
{
    register v4si t asm("$15");
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(z));
    zw = t;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Node;

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    Node *&operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
};
template <typename _Iterator>
inline bool operator!=(const __normal_iterator<_Iterator> &a, const __normal_iterator<_Iterator> &b)
{
    return a.base() != b.base();
}
typedef __normal_iterator<Node **> iterator;

struct Vec {
    Node **_M_start;
    Node **_M_finish;
    Node **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

struct Node {
    u8 pad[0x30];
    v4sf pos;
    u8 pad40[0x60];
    Vec links;
};

extern "C" s32 isDebugDisplayOn(void) throw();
extern "C" void EntityTransform_drawBox(void *, v4si, u8) throw();
extern "C" void DbgDraw_addLine(DbgDraw *, v4si, v4si, v4si, v4si) throw();

extern "C" void ReviveEntityPoint_draw(Node *self)
{
    Scope scope;
    EntityTransform_drawBox(&self->pos, Vec4(1.0f, 0.0f, 1.0f, 1.0f), 0);
    if (isDebugDisplayOn() == 0)
        return;
    for (iterator it = self->links.begin(); it != self->links.end(); ++it) {
        f32 one = 1.0f;
        f32 zero = 0.0f;
        v4si zw = Vec4T7(zero, zero, one, one);
        EntityTransform_drawBox(&(*it)->pos, zw, 0);
        DbgDraw &d = GetD_0072C6E0();
        /* matching device: stage the low and high pairs separately and retain both through the pack. */
        register v4si lo asm("t5");
        __asm__("ppacw %0,%1,%2" : "=r"(lo) : "r"(8.0f), "r"(zero));
        v4si zw1;
        __asm__("ppacw %0,%1,%2" : "=r"(zw1) : "r"(one), "r"(zero));
        /* matching device: reuse the low pair register for the packed offset. */
        register v4si offset asm("t5") = __builtin_mips5900_ppacw(zw1, lo);
        __asm__("" : "+r"(offset) : "r"(zw1));
        /* matching device: transfer the offset before loading the point into vf1. */
        v4sf off = (v4sf)offset;
        __asm__("" : "+j"(off) : : "vf1");
        v4sf pos = (*it)->pos;
        v4sf to = __builtin_mips5900_vadd(15, pos, off, pos);
        /* matching device: pack the color with the same upper pair. */
        v4si xy1;
        __asm__("ppacw %0,%1,%2" : "=r"(xy1) : "r"(zero), "r"(one));
        v4si endColor = __builtin_mips5900_ppacw(zw1, xy1);
        v4si startColor = Vec4(one, zero, one, one);
        /* matching device: retain vf2 and both colors until the endpoint is ready for transfer. */
        __asm__("" : "+j"(to) : "j"(off), "r"(endColor), "r"(startColor));
        DbgDraw_addLine(&d, (v4si)self->pos, startColor, (v4si)to, endColor);
    }
}
