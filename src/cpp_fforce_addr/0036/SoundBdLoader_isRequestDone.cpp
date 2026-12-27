/* matching device: -Os -G0 -fforce-addr preserves the instruction order and register allocation. */
struct Item { int pad[9]; int value; };
template <class T> struct _Deque_iterator;
template <class T> struct deque;
extern "C" {
void *deque_incrementIterator_SoundBdRequest(void *it) throw();
}

template <class T>
struct _Deque_iterator {
    T *_M_cur; T *_M_first; T *_M_last; T **_M_node;
    _Deque_iterator() : _M_cur(0), _M_first(0), _M_last(0), _M_node(0) {}
    _Deque_iterator(T *c, T *f, T *l, T **n) : _M_cur(c), _M_first(f), _M_last(l), _M_node(n) {}
    _Deque_iterator(const _Deque_iterator &x)
        : _M_cur(x._M_cur), _M_first(x._M_first), _M_last(x._M_last), _M_node(x._M_node) {}
    _Deque_iterator &operator++() { deque_incrementIterator_SoundBdRequest(this); return *this; }
    T &operator*() const { return *_M_cur; }
    bool operator==(const _Deque_iterator &x) const { return _M_cur == x._M_cur; }
    bool operator!=(const _Deque_iterator &x) const { return !(*this == x); }
};

template <class T>
struct _Deque_base {
    T **_M_map; int _M_map_size; _Deque_iterator<T> _M_start; _Deque_iterator<T> _M_finish;
};
template <class T>
struct deque : _Deque_base<T> {
    typedef _Deque_iterator<T> iterator;
    iterator begin() { return iterator(this->_M_start._M_cur, this->_M_start._M_first, this->_M_start._M_last, this->_M_start._M_node); }
    iterator end() { return iterator(this->_M_finish._M_cur, this->_M_finish._M_first, this->_M_finish._M_last, this->_M_finish._M_node); }
};

/* Tells whether the file of the request with this number is completely loaded. */
extern "C" int SoundBdLoader_isRequestDone(int address, int value)
{
    deque<Item *> **self = reinterpret_cast<deque<Item *> **>(address);
    deque<Item *>::iterator it;
    for (it = (*self)->begin(); it != (*self)->end(); ++it) {
        if ((*it)->value == value)
            return 0;
    }
    return 1;
}
