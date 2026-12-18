#include "common.h"

inline void *operator new(unsigned int, void *p) throw() { return p; }

typedef unsigned int size_t;
extern "C" {
void *malloc(size_t) throw();
void *func_0044E280(size_t) throw();
}

struct malloc_alloc {
    static void *allocate(size_t __n) {
        void *__result = malloc(__n);
        if (0 == __result) __result = func_0044E280(__n);
        return __result;
    }
};

/* The payload occupies one word after the two links. */
typedef s32 Key;

template <class T1, class T2>
inline void _Construct(T1 *p, const T2 &v) { new ((void *)p) T1(v); }

struct _List_node_base {
    _List_node_base *_M_next;
    _List_node_base *_M_prev;
};
struct _List_node : _List_node_base {
    Key _M_data;
};
struct _List_iterator_base {
    _List_node_base *_M_node;
    _List_iterator_base(_List_node_base *__x) : _M_node(__x) {}
    _List_iterator_base() {}
};
struct _List_iterator : _List_iterator_base {
    _List_iterator(_List_node *__x) : _List_iterator_base(__x) {}
    _List_iterator() {}
    _List_iterator(const _List_iterator &__x) : _List_iterator_base(__x._M_node) {}
};

struct List {
    _List_node *_M_node;
    _List_iterator end() { return _M_node; }
    _List_node *_M_get_node() { return (_List_node *)malloc_alloc::allocate(sizeof(_List_node)); }
    _List_node *_M_create_node(const Key &__x)
    {
        _List_node *__p = _M_get_node();
        _Construct(&__p->_M_data, __x);
        return __p;
    }
    _List_iterator insert(_List_iterator __position, const Key &__x)
    {
        _List_node *__tmp = _M_create_node(__x);
        __tmp->_M_next = __position._M_node;
        __tmp->_M_prev = __position._M_node->_M_prev;
        __position._M_node->_M_prev->_M_next = __tmp;
        __position._M_node->_M_prev = __tmp;
        return __tmp;
    }
    void push_back(const Key &__x) { insert(end(), __x); }
};

extern "C" List D_0063D838;
extern "C" s32 func_0016DB1C(s32 value) {
    /* matching device: keep the key on the stack without blocking the list address load. */
    asm("" : "+m"(value));
    D_0063D838.push_back(value);
    return 0;
}
