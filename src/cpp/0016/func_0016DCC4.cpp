#include "common.h"

struct Shared_0016DCC4 {
    /* The virtual table pointer is at offset 0; the deleting destructor is its second entry. */
    virtual ~Shared_0016DCC4() throw();
    char pad[0x2C];
    int refs;
};
/* matching device: the sized free routine takes a pointer here and does not throw. */
extern "C" void func_0049FE8C(void *p, unsigned int n) throw();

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
    void _M_put_node(_Node *p) { func_0049FE8C(p, 1); }
    iterator erase(iterator __position)
    {
        _List_node_base *__next_node = __position._M_node->_M_next;
        _List_node_base *__prev_node = __position._M_node->_M_prev;
        _Node *__n = (_Node *)__position._M_node;
        __prev_node->_M_next = __next_node;
        __next_node->_M_prev = __prev_node;
        _M_put_node(__n);
        return iterator((_Node *)__next_node);
    }
};
extern list<Shared_0016DCC4 *> D_0063D838;

/* Drops one reference; the last one deletes the object and its list node. */
extern "C" int func_0016DCC4(Shared_0016DCC4 *x)
{
    for (list<Shared_0016DCC4 *>::iterator it = D_0063D838.begin(); it != D_0063D838.end(); it++) {
        Shared_0016DCC4 *p = *it;
        if (p == x) {
            if (--p->refs <= 0) {
                delete p;
                D_0063D838.erase(it);
            }
            return 0;
        }
    }
    return 0x8000;
}
