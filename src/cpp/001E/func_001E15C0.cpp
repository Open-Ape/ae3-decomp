#include "common.h"

struct Elem;

struct Iter {
    Elem **cur;
    Iter() : cur(0) {}
    explicit Iter(Elem **const &p) : cur(p) {}
    Elem *&operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
    Elem **const &base() const { return cur; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.base() != b.base(); }

struct Vec {
    Elem **start, **finish, **eos;
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
};
struct Mgr {
    Vec a;
    Vec b;
};

extern "C" Mgr *D_0063F8EC;
extern "C" s32 func_003704E8(s32);
extern "C" void func_001E0F08(void *);
extern "C" void func_001E1314(void);

extern "C" void func_001E15C0(void)
{
    Iter it;
    for (it = D_0063F8EC->a.begin(); it != D_0063F8EC->a.end(); ++it)
        func_001E0F08((void *)func_003704E8((s32)*it));
    for (it = D_0063F8EC->b.begin();; ++it) {
        /* matching device: retain the iterator across the end test. */
        __asm__ volatile("" : : "m"(it));
        if (!(it != D_0063F8EC->b.end())) {
            func_001E1314();
            return;
        }
        func_001E0F08((void *)func_003704E8((s32)*it));
    }
}
