#include "common.h"
typedef unsigned int size_t;
struct O_0015F580;
extern "C" {
void *func_0041B800(size_t n);
void func_0041A3B0(void *p) throw();
void func_0015F49C(O_0015F580 *self, int id) throw();
void func_0015F580(O_0015F580 *self) throw();
}

struct Name { u128 a, b; };
extern "C" Name Octaword_fromText(const char *) throw();
extern "C" char D_006CD618[];
struct O_0015F580 {
    Name name;
    char pad[0x100 - 0x20];
    static void *operator new(size_t n) { return func_0041B800(n); }
    static void operator delete(void *p) { func_0041A3B0(p); }
    O_0015F580(int id) { func_0015F49C(this, id); }
    ~O_0015F580() { func_0015F580(this); }
};

struct _List_node_base {
    _List_node_base *_M_next;
    _List_node_base *_M_prev;
};
template <class _Tp>
struct _List_node : _List_node_base {
    _Tp _M_data;
};
struct _List_iterator_base {
    _List_node_base *_M_node;
    _List_iterator_base(_List_node_base *__x) : _M_node(__x) {}
    _List_iterator_base() {}
};
template <class _Tp, class _Ref, class _Ptr>
struct _List_iterator : _List_iterator_base {
    typedef _List_iterator<_Tp, _Tp &, _Tp *> iterator;
    typedef _List_node<_Tp> _Node;
    _List_iterator(_Node *__x) : _List_iterator_base(__x) {}
    _List_iterator() {}
    _List_iterator(const iterator &__x) : _List_iterator_base(__x._M_node) {}
};

extern "C" void *func_0044E420(size_t n) throw();
inline void *operator new(size_t, void *p) throw() { return p; }

template <class _Tp>
struct list {
    typedef _List_node<_Tp> _Node;
    typedef _List_iterator<_Tp, _Tp &, _Tp *> iterator;
    _Node *_M_node;
    iterator end() { return _M_node; }
    _Node *_M_create_node(const _Tp &__x)
    {
        _Node *__p = (_Node *)func_0044E420(sizeof(_Node));
        new (&__p->_M_data) _Tp(__x);
        return __p;
    }
    iterator insert(iterator __position, const _Tp &__x)
    {
        _Node *__tmp = _M_create_node(__x);
        __tmp->_M_next = __position._M_node;
        __tmp->_M_prev = __position._M_node->_M_prev;
        __position._M_node->_M_prev->_M_next = __tmp;
        __position._M_node->_M_prev = __tmp;
        return __tmp;
    }
    void push_back(const _Tp &__x) { insert(end(), __x); }
};

/* The owner and list layout are inferred from the insertion at offset 8. */
struct Mgr {
    char pad[8];
    list<O_0015F580 *> objs;
};
struct Owner {
    Mgr *mgr;
};

extern "C" O_0015F580 *func_0015FA3C(Owner *self)
{
    O_0015F580 *p = new O_0015F580(0);
    p->name = Octaword_fromText(D_006CD618);
    self->mgr->objs.push_back(p);
    /* matching device: reload the result from the local passed to push_back. */
    return *(O_0015F580 *volatile *)&p;
}
