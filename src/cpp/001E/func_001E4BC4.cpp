// Changes one of the three tints of a text to a color in the course of some seconds; an index past the end stands for
// the first one. The first call makes the tints.
#include "text_panel.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Elem;

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    Elem *&operator*() const { return *_M_current; }
};
typedef __normal_iterator<Elem **> iterator;

struct Vec {
    Elem **_M_start;
    Elem **_M_finish;
    Elem **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    Elem *&operator[](u32 n) { return *(begin() + n); }
};

static inline Vec &tintsOf(TextPanel *panel) { return *(Vec *)&panel->tints; }

extern char D_006DB828[];
extern "C" {
void *func_0041B800(s32);
s32 func_001E2560(Elem *);
s32 func_004CBCD4(Vec *, Elem *const &);
s32 func_004159F8(const char *);
s32 func_001E2464(Elem *, v4si, f32);
}

extern "C" void func_001E4BC4(TextLabel *self, f32 x, f32 y, f32 z, f32 w, f32 s, u32 idx)
{
    TextPanel *p;
    u32 n;
    s32 i;

#ifndef VERSION_SCPS_15096
    self->panel->tintFrame = 0;
#endif
    if (tintsOf(self->panel)._M_start == tintsOf(self->panel)._M_finish) {
        for (i = 0; i < 3; i++) {
            Elem *e = (Elem *)func_0041B800(4);
            func_001E2560(e);
            func_004CBCD4(&tintsOf(self->panel), (Elem *)e);
        }
    }
    p = self->panel;
    n = tintsOf(p)._M_finish - tintsOf(p)._M_start;
    if (!(idx < n)) idx = 0;
    if (!(idx < n)) func_004159F8(D_006DB828);
    {
        Elem *e = tintsOf(p)[idx];
        if (e != 0) {
            func_001E2464(e, Vec4(x, y, z, w), s);
        }
    }
}
