#include "common.h"
typedef unsigned int size_t;

extern "C" void *memset(void *, s32, size_t);

inline void *operator new(size_t, void *p) throw() { return p; }
extern "C" void *func_0044E420(u32 n);

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));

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

template <class _Tp>
struct list {
    typedef _List_node<_Tp> _Node;
    typedef _List_iterator<_Tp, _Tp &, _Tp *> iterator;
    _Node *_M_node;
    iterator end() { return _M_node; }
    _Node *_M_get_node() { return (_Node *)func_0044E420(sizeof(_Node)); }
    _Node *_M_create_node(const _Tp &__x)
    {
        _Node *__p = _M_get_node();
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

struct Obj_0010C6E4;
struct Ref_0010C6E4 {
    Obj_0010C6E4 *p;
    Ref_0010C6E4(Obj_0010C6E4 *q) : p(q) {}
    Ref_0010C6E4(const Ref_0010C6E4 &o) : p(o.p) {}
};
extern "C" list<Ref_0010C6E4> *D_00630278;
extern "C" void *D_006A3550;

struct Obj_0010C6E4 {
    void *vt;
    u8 buf[0x20];
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    u8 b38;
    u8 b39;
    u8 b3A;
};

extern "C" void func_0010C6E4(Obj_0010C6E4 *self)
{
    self->vt = &D_006A3550;
    self->f28 = 0;
    self->f30 = 0;
    self->b38 = 0;
    self->f24 = 0;
    self->f2C = 0;
    self->b3A = 0;
    self->b39 = 0;
    memset(self->buf, 0, sizeof(self->buf));
    self->f34 = -1;
    D_00630278->insert(D_00630278->end(), self);
}
