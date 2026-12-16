// func_0015FE4C: std::list<T>::size() (GCC 3.2 libstdc++: distance -> __distance with an iterator_category tag) of
// the list at +8 in the referenced object.
struct input_iterator_tag {};
struct bidirectional_iterator_tag : input_iterator_tag {};
struct _List_node_base {
    _List_node_base *_M_next;
    _List_node_base *_M_prev;
};
template <class _Tp>
struct _List_node : _List_node_base {
    _Tp _M_data;
};
struct _List_iterator_base {
    typedef bidirectional_iterator_tag iterator_category;
    typedef int difference_type;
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
    _Self &operator++() { this->_M_incr(); return *this; }
};
template <class _Iter>
inline typename _Iter::iterator_category __iterator_category(const _Iter &)
{
    return typename _Iter::iterator_category();
}
template <class _InputIterator>
inline typename _InputIterator::difference_type
__distance(_InputIterator __first, _InputIterator __last, input_iterator_tag)
{
    typename _InputIterator::difference_type __n = 0;
    while (__first != __last) {
        ++__first;
        ++__n;
    }
    return __n;
}
template <class _InputIterator>
inline typename _InputIterator::difference_type
distance(_InputIterator __first, _InputIterator __last)
{
    return __distance(__first, __last, __iterator_category(__first));
}
template <class _Tp>
struct list {
    typedef _List_node<_Tp> _Node;
    typedef _List_iterator<_Tp, _Tp &, _Tp *> iterator;
    typedef _List_iterator<_Tp, const _Tp &, const _Tp *> const_iterator;
    _Node *_M_node;
    const_iterator begin() const { return (_Node *)(_M_node->_M_next); }
    const_iterator end() const { return _M_node; }
    unsigned int size() const { return distance(begin(), end()); }
};

struct Holder {
    char pad[8];
    list<void *> l;
};
struct O_0015FE4C {
    Holder *holder;
};

extern "C" unsigned int func_0015FE4C(O_0015FE4C *self)
{
    return self->holder->l.size();
}
