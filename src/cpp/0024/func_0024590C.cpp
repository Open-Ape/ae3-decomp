// func_0024590C: for (it = list.begin(); it != list.end(); it++) it->update(arg); list.clear();  (std::vector<Elem>,
// sizeof 0x80, virtual dtor slot 9) Elem has an out-of-line copy assignment: the (dead) copy loop of erase() calls
// it, so the second end() load is not CSE'd before the loop is removed, giving retail's separate last / destroy-end
// registers (s1/s3).
#include "common.h"

struct Elem;
extern "C" void func_002459E8(Elem *e, s32 arg) throw();

struct Elem {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual ~Elem();
    Elem &operator=(const Elem &);
    u8 pad[0x7C];
    void update(s32 arg) { func_002459E8(this, arg); }
};

inline void destroy(Elem *p) { p->~Elem(); }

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

extern "C" Vec D_006490D8;

static inline void clearv(Vec *v) { v->clear(); }

extern "C" void func_0024590C(s32 arg)
{
    for (Iter it = D_006490D8.begin(); it != D_006490D8.end(); it++) {
        it->update(arg);
    }
    clearv(&D_006490D8);
}
