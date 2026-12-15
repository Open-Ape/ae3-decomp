#include "common.h"

extern "C" {
void *memmove(void *dst, const void *src, unsigned int n) throw();
struct Res;
void func_00267E74(Res *) throw();
void func_002678C4(Res *) throw();
void func_0041A3B0(void *p) throw();
}

inline void operator delete(void *p) throw() { func_0041A3B0(p); }

struct Res { ~Res() { func_002678C4(this); } };
template <class T>
inline T *__copy_trivial(const T *first, const T *last, T *result)
{
    memmove(result, first, sizeof(T) * (last - first));
    return result + (last - first);
}

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator operator++(int) { return __normal_iterator(_M_current++); }
    __normal_iterator operator+(int n) const { return __normal_iterator(_M_current + n); }
    Res *&operator*() const { return *_M_current; }
};
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }

typedef __normal_iterator<Res **> iterator;

inline iterator copy(iterator first, iterator last, iterator result)
{
    return iterator(__copy_trivial<Res *>(first.base(), last.base(), result.base()));
}

struct Vec {
    Res **_M_start;
    Res **_M_finish;
    Res **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    iterator erase(iterator __position)
    {
        if (__position + 1 != end())
            copy(__position + 1, end(), __position);
        --_M_finish;
        return __position;
    }
};

extern "C" bool func_00240064(Vec *v, Res *r)
{
    for (iterator it = v->begin(); it != v->end(); ++it) {
        if (*it == r) {
            func_00267E74(*it);
            delete *it;
            v->erase(it);
            return 1;
        }
    }
    return 0;
}
