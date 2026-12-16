#include "common.h"
typedef unsigned int size_t;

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
    void _M_incr() { _M_node = _M_node->_M_next; }
    bool operator==(const _List_iterator_base &__x) const { return _M_node == __x._M_node; }
    bool operator!=(const _List_iterator_base &__x) const { return _M_node != __x._M_node; }
};
template <class _Tp, class _Ref, class _Ptr>
struct _List_iterator : _List_iterator_base {
    typedef _List_iterator<_Tp, _Tp &, _Tp *> iterator;
    typedef _List_iterator<_Tp, _Ref, _Ptr> _Self;
    typedef _List_node<_Tp> _Node;
    _List_iterator(_Node *__x) : _List_iterator_base(__x) {}
    _List_iterator() {}
    _List_iterator(const iterator &__x) : _List_iterator_base(__x._M_node) {}
    _Ref operator*() const { return ((_Node *)_M_node)->_M_data; }
    _Self &operator++() { this->_M_incr(); return *this; }
    _Self operator++(int) { _Self __tmp = *this; this->_M_incr(); return __tmp; }
};
template <class _Tp>
struct list {
    typedef _List_node<_Tp> _Node;
    typedef _List_iterator<_Tp, _Tp &, _Tp *> iterator;
    _Node *_M_node;
    iterator begin() { return (_Node *)(_M_node->_M_next); }
    iterator end() { return _M_node; }
};

typedef int v4si __attribute__((vector_size(16)));

/* matching device: ppach/nor/sltiu asm tail of the 128-bit compare, as in func_0019E7BC */
static inline s32 Eq128(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    u128 a, b;
};

static inline int operator==(const Name &x, const Name &y)
{
    return Eq128(x.a, y.a) && Eq128(x.b, y.b);
}

struct Item_0015FDB0 {
    Name name;
};
struct Mgr_0015FDB0 {
    u8 pad[8];
    list<Item_0015FDB0 *> items;
};
struct Owner_0015FDB0 {
    Mgr_0015FDB0 *mgr;
};

extern "C" Item_0015FDB0 *func_0015FDB0(Owner_0015FDB0 *self, const Name &name)
{
    Mgr_0015FDB0 *m = self->mgr;
    list<Item_0015FDB0 *>::iterator it;
    for (it = m->items.begin(); it != m->items.end(); it++) {
        Item_0015FDB0 *p = *it;
        if (p && p->name == name)
            return p;
        /* matching device: reload the end sentinel after advancing. */
        __asm__ volatile("" : "+r"(m));
    }
    return 0;
}
