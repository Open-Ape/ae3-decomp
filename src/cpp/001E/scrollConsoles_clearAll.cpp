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
extern "C" s32 SHandle_h2p(s32);
extern "C" void ScrollConsole_clear(void *);
extern "C" void scrollConsoles_update(void);

/* Deletes the lines of all scroll consoles, active or waiting, and updates them. Nobody calls it. */
extern "C" void scrollConsoles_clearAll(void)
{
    Iter it;
    for (it = D_0063F8EC->a.begin(); it != D_0063F8EC->a.end(); ++it)
        ScrollConsole_clear((void *)SHandle_h2p((s32)*it));
    for (it = D_0063F8EC->b.begin();; ++it) {
        /* matching device: retain the iterator across the end test. */
        __asm__ volatile("" : : "m"(it));
        if (!(it != D_0063F8EC->b.end())) {
            scrollConsoles_update();
            return;
        }
        ScrollConsole_clear((void *)SHandle_h2p((s32)*it));
    }
}
