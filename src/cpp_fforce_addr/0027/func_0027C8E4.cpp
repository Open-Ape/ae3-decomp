#include "common.h"
template <class P> struct Iter {
    P cur;
    explicit Iter(const P &p) : cur(p) {}
    const P &base() const { return cur; }
};
template <class P> inline s32 operator-(const Iter<P> &a, const Iter<P> &b) { return a.base() - b.base(); }
template <int N> struct Rec { char b[N]; };
template <class T> struct Vec {
    s32 alloc; T *start, *finish, *end_;
    typedef Iter<const T *> CI;
    CI begin() const { return CI(start); }
    CI end() const { return CI(finish); }
    u32 size() const { return u32(end() - begin()); }
};
struct Pool { Vec<Rec<96> > a; Vec<Rec<96> > b; Vec<Rec<112> > c; Vec<Rec<80> > d; Vec<Rec<128> > e; };
/* Lists every entry of the five tables: each table has its own code range. */
extern "C" void func_0027C8E4(Pool *p, s32 *out)
{
    s32 n = 0;
    for (u32 i = 0; i < p->d.size(); i++) out[n++] = i + 0x1000;
    for (u32 i = 0; i < p->a.size(); i++) out[n++] = i + 0x2000;
    for (u32 i = 0; i < p->b.size(); i++) out[n++] = i + 0x3000;
    for (u32 i = 0; i < p->c.size(); i++) out[n++] = i + 0x4000;
    for (u32 i = 0; i < p->e.size(); i++) out[n++] = i + 0x5000;
}
