#include "common.h"

/* The iteration stride is four bytes. The second pass clears the vector. */
struct Elem;
extern "C" void func_0049F4A0(Elem *) throw();
extern "C" void func_0049F498(Elem *) throw();
extern "C" char EffectPlacerEntity_vtable[], Entity_vtable[];

struct Elem {
    s32 value;
    void update() { func_0049F4A0(this); }
};

inline void destroy(Elem *p) { func_0049F498(p); }

/* matching device: preserve the iterator temporaries of vector erase.
   Trivial element assignment lets the compiler share the end pointer. */
struct false_type {};
struct true_type {};
struct random_access_iterator_tag {};
struct Iter {
    Elem *_M_current;
    Iter() : _M_current(0) {}
    explicit Iter(Elem *const &p) : _M_current(p) {}
    Elem &operator*() const { return *_M_current; }
    Elem *operator->() const { return _M_current; }
    Iter &operator++() { ++_M_current; return *this; }
    Iter operator++(int) { return Iter(_M_current++); }
    Elem *const &base() const { return _M_current; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.base() != b.base(); }
inline int operator-(const Iter &a, const Iter &b) { return a.base() - b.base(); }

template <class I> inline void destroy_aux(I first, I last, false_type)
{
    for (; first != last; ++first) destroy(&*first);
}
template <class I> inline void destroy_range(I first, I last)
{
    destroy_aux(first, last, false_type());
}
template <class I, class O> inline O copy_ra(I first, I last, O result, random_access_iterator_tag)
{
    for (int n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}
template <class I, class O> inline O copy_aux2(I first, I last, O result, false_type)
{
    return copy_ra(first, last, result, random_access_iterator_tag());
}
template <class I, class O> inline O copy_aux(I first, I last, O result, Elem *)
{
    return copy_aux2(first, last, result, false_type());
}
template <class I> inline Iter copy_ni2(I first, I last, Iter result, true_type)
{
    return Iter(copy_aux(first, last, result.base(), (Elem *)0));
}
inline Iter copy_ni1(Iter first, Iter last, Iter result, true_type)
{
    return copy_ni2(first.base(), last.base(), result, true_type());
}
inline Iter copy_range(Iter first, Iter last, Iter result)
{
    return copy_ni1(first, last, result, true_type());
}

struct Vec {
    Elem *start, *finish, *eos;
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
    Iter erase(Iter first, Iter last)
    {
        Iter i(copy_range(last, end(), first));
        destroy_range(i, end());
        finish = finish - (last - first);
        return first;
    }
    void clear() { erase(begin(), end()); }
};

extern "C" Vec D_0063D710;

/* matching device: keep clear in its own inline call after iteration. */
static inline void clearv(Vec *v) { v->clear(); }

extern "C" void EffectPlacerEntity_destruct_base(void **self)
{
    *self = EffectPlacerEntity_vtable;
    for (Iter it = D_0063D710.begin(); it != D_0063D710.end(); it++) {
        it->update();
    }
    clearv(&D_0063D710);
    *self = Entity_vtable;
}
