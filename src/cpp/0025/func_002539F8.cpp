/* Appends the pair (a, b) to the vector D_00649428, creating the empty vector on first use
   (std::vector<Pair>::push_back; reallocation through _M_insert_aux = func_0050C034). */
#include "common.h"

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct Pair {
    s32 a, b;
    Pair(s32 a_, s32 b_) : a(a_), b(b_) {}
    Pair(const Pair &o) : a(o.a), b(o.b) {}
};

struct PairVec;
extern "C" void func_0050C034(PairVec *, Pair *, const Pair &);

static inline Pair make_pair(s32 a, s32 b)
{
    Pair r(a, b);
    return r;
}

struct Alloc {
    Alloc() {}
    ~Alloc() {}
};

struct PairVec {
    Pair *begin;
    Pair *end;
    Pair *cap;
    PairVec(const Alloc &a = Alloc()) : begin(0), end(0), cap(0) {}
    void push_back(const Pair &x)
    {
        if (end != cap) {
            new (end) Pair(x);
            ++end;
        } else {
            func_0050C034(this, end, x);
        }
    }
};

extern "C" {
extern PairVec *D_00649428;

void func_002539F8(s32 a, s32 b)
{
    /* matching device: preserve allocator temporary before the pair. */
    int storage[4];
    if (D_00649428 == 0)
        D_00649428 = new PairVec;
    D_00649428->push_back(make_pair(a, b));
}
}
