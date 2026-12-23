#include "game/entity.h"

struct Elem { s32 v; };

struct Iter {
    Elem *cur;
    Iter() {}
    explicit Iter(Elem *const &p) : cur(p) {}
    Elem &operator*() const { return *cur; }
    Iter &operator++()
    {
        /* matching device: read the cursor before fetching the new end pointer. */
        cur = ((volatile Iter *)this)->cur + 1;
        return *this;
    }
    Elem *const &base() const { return cur; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.base() != b.base(); }

struct Vec {
    Elem *start, *finish;
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
};

extern "C" {
extern Vec D_0063D710;
void func_0049F4A0(Elem *) throw();
void func_0049F50C(Vec *, Elem *, Elem *) throw();
}

typedef simd::Octaword Name;
struct EffectPlacerEntity : Entity {
    EffectPlacerEntity();
    virtual void *query(u128 part);
    virtual ~EffectPlacerEntity() throw();
};

EffectPlacerEntity::~EffectPlacerEntity() throw()
{
    for (Iter it = D_0063D710.begin(); it != D_0063D710.end(); ++it)
        func_0049F4A0(&*it);
    func_0049F50C(&D_0063D710, D_0063D710.start, D_0063D710.finish);
}
