#include "common.h"

struct Item {
    virtual void f0();
    virtual void f1();
    virtual void f2(void *);
    virtual void f3(void *);
};
typedef Item *Elem;

struct Iter {
    Elem *cur;
    Iter() {}
    explicit Iter(Elem *const &p) : cur(p) {}
    Elem &operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
    Elem *const &base() const { return cur; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.base() != b.base(); }
struct Vec {
    void *owner;
    Elem *start, *finish;
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
};

extern "C" void func_0027ED1C(Vec *v)
{
    for (Iter it = v->begin(); it != v->end(); ++it)
        (*it)->f3(v->owner);
}
