/* matching device: -fno-strict-aliasing for placement construction */
#include "common.h"
typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

struct T {
    float x;
    s128 q;
    T(const T &v) : x(v.x), q(v.q) {}
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};

typedef T _Tp;
typedef __normal_iterator<_Tp *> iterator;

struct vector;
extern "C" void func_0050F79C(vector *v, iterator __position, const _Tp &__x);

struct vector {
    int field;
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    iterator end() { return iterator(_M_finish); }
};

extern "C" int func_00260534(vector *v, const _Tp &__x) {
    if (v->_M_finish != v->_M_end_of_storage) {
        new (v->_M_finish) _Tp(__x);
        ++v->_M_finish;
    } else
        func_0050F79C(v, v->end(), __x);
    return 1;
}
