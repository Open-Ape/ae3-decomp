#include "common.h"
struct O_0015F580;
extern "C" void func_0015F580(O_0015F580 *self) throw();
struct O_0015F580 {
    char pad[0xF4];
    int id;
    ~O_0015F580() { func_0015F580(this); }
};
extern "C" void func_0049CFA0(void *p, unsigned int n) throw();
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
    void _M_decr() { _M_node = _M_node->_M_prev; }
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
    _Self &operator--() { this->_M_decr(); return *this; }
    _Self operator--(int) { _Self __tmp = *this; this->_M_decr(); return __tmp; }
};
template <class _Tp>
struct list {
    typedef _List_node<_Tp> _Node;
    typedef _List_iterator<_Tp, _Tp &, _Tp *> iterator;
    _Node *_M_node;
    iterator begin() { return (_Node *)(_M_node->_M_next); }
    iterator end() { return _M_node; }
    void _M_put_node(_Node *p) { func_0049CFA0(p, 1); }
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
struct Mgr {
    char pad[8];
    list<O_0015F580 *> objs;
};
struct Owner {
    Mgr *mgr;
};
extern "C" int func_0015FBF4(Owner *self, O_0015F580 *x)
{
    for (list<O_0015F580 *>::iterator it = self->mgr->objs.begin(); it != self->mgr->objs.end(); it++) {
        O_0015F580 *p = *it;
        if (p == x) {
            delete p;
            self->mgr->objs.erase(it);
            return 0;
        }
    }
    return 0x8000;
}
