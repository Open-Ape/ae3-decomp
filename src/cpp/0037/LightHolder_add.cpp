#include "common.h"
typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

struct T {
    s128 data[5];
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
extern "C" void vector_insert_LightParam(vector *v, iterator __position, const _Tp &__x);

struct vector {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    iterator end() { return iterator(_M_finish); }
};

struct Owner { int field; vector *items; };

/* Appends a named set of light settings to the list of the stage; called by the stage script through light_param. */
extern "C" void LightHolder_add(Owner *self, const _Tp &__x) {
    vector *v = self->items;
    if (v->_M_finish != v->_M_end_of_storage) {
        new (v->_M_finish) _Tp(__x);
        ++v->_M_finish;
    } else
        vector_insert_LightParam(v, v->end(), __x);
}
