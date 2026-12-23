// Changes one of the three shades of a text to a color in the course of some seconds; an index past the end stands for
// the first one. The first call makes the shades (push_back inlined; the members of the vector are read through
// references, so that the compiler combines their addresses as in retail).
#include "text_panel.h"

typedef unsigned int size_t;
typedef int v4si __attribute__((vector_size(16)));

inline void *operator new(size_t, void *p) throw() { return p; }

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern "C" {
void *func_0041B800(size_t) throw();
s32 func_001E2560(void *) throw();
}
struct Elem {
    s32 f0;
    static void *operator new(size_t n) { return func_0041B800(n); }
    Elem() { func_001E2560(this); }
};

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

struct Vec;
extern "C" void func_004C99FC(Vec *v, iterator __position, Elem *const &__x) throw();

struct Vec {
    Elem **_M_start;
    Elem **_M_finish;
    Elem **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    Elem *&operator[](u32 n) { return *(begin() + n); }
    void push_back(Elem *const &__x)
    {
        Elem **&f = _M_finish;
        Elem **&e = _M_end_of_storage;
        if (f != e) {
            new (f) Elem *(__x);
            ++f;
        } else
            func_004C99FC(this, end(), __x);
    }
};

static inline Vec &shadesOf(TextPanel *panel) { return *(Vec *)&panel->shades; }

extern char D_006DB828[];
extern "C" {
s32 func_004159F8(const char *) throw();
s32 func_001E2464(Elem *, v4si, f32) throw();
}

extern "C" void func_001E4A64(TextLabel *self, u32 idx, f32 x, f32 y, f32 z, f32 w, f32 s)
{
    TextPanel *p;
    u32 n;
    s32 i;

    if (shadesOf(self->panel)._M_start == shadesOf(self->panel)._M_finish) {
        for (i = 2; i >= 0; i--) {
            shadesOf(self->panel).push_back(new Elem);
        }
    }
    p = self->panel;
    n = shadesOf(p)._M_finish - shadesOf(p)._M_start;
    if (!(idx < n)) idx = 0;
    if (!(idx < n)) func_004159F8(D_006DB828);
    {
        Elem *e = shadesOf(p)[idx];
        if (e != 0) {
            func_001E2464(e, Vec4(x, y, z, w), s);
        }
    }
}
