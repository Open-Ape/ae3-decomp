// The queue's clear: delete[]s every buffer held in its std::deque<char *> (+8), then the deque's clear.
// Placeholder names. deque_incrementIterator_ConsoleLine = deque iterator operator++ (out of line), deque_clear_ConsoleLine = deque::clear
// (out of line), _ZdaPv (0x0041A3D8) = operator delete[].
template <class T> struct _Deque_iterator;
template <class T> struct deque;
extern "C" {
_Deque_iterator<char *> *deque_incrementIterator_ConsoleLine(_Deque_iterator<char *> *it) throw();
void deque_clear_ConsoleLine(deque<char *> *d) throw();
}
void operator delete[](void *) throw();

template <class T>
struct _Deque_iterator {
    T *_M_cur; T *_M_first; T *_M_last; T **_M_node;
    _Deque_iterator() {}
    _Deque_iterator(T *c, T *f, T *l, T **n) : _M_cur(c), _M_first(f), _M_last(l), _M_node(n) {}
    _Deque_iterator(const _Deque_iterator &x)
        : _M_cur(x._M_cur), _M_first(x._M_first), _M_last(x._M_last), _M_node(x._M_node) {}
    _Deque_iterator &operator++() { deque_incrementIterator_ConsoleLine(this); return *this; }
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
    void clear() { deque_clear_ConsoleLine(this); }
};
struct Queue {
    int f0, f4;
    deque<char *> d;
    typedef deque<char *>::iterator iterator;
    iterator begin() { return iterator(d._M_start._M_cur, d._M_start._M_first, d._M_start._M_last, d._M_start._M_node); }
    iterator end() { return iterator(d._M_finish._M_cur, d._M_finish._M_first, d._M_finish._M_last, d._M_finish._M_node); }
};

static inline bool ne1(const Queue::iterator &a, const Queue::iterator &b) { return a != b; }
static inline bool ne2(const Queue::iterator &a, const Queue::iterator &b) { return ne1(a, b); }
static inline bool ne3(const Queue::iterator &a, const Queue::iterator &b) { return ne2(a, b); }

extern "C" void ScrollConsoleState_clear(Queue *q)
{
    Queue::iterator it;
    for (it = q->begin(); ne3(it, q->end()); ++it)
        delete[] *it;
    q->d.clear();
}
