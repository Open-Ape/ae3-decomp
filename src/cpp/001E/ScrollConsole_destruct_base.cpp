// Frees owner->queue (+0x50): the queue's clear, then its std::deque member's destructor (trivial element type,
// GCC 3.2 libstdc++ shape: _Destroy -> __destroy_aux(__true_type), ~_Deque_base), then operator delete.
// Placeholder names. ScrollConsoleState_clear = the queue's clear, deque_copyIterator_ConsoleLine = deque iterator copy ctor (out of line),
// deque_destruct_base_ConsoleLine = ~_Deque_base, _ZdlPv (0x0041A3B0) = operator delete.
// The deque destructor is called explicitly: leaving it to the queue's destructor as a member cleanup (implicit or
// user-declared ~Queue) puts the four iterator copies in the reverse stack order and needs one more saved register.
template <class T> struct _Deque_iterator;
struct Elem { int a, b; };
extern "C" {
void deque_copyIterator_ConsoleLine(_Deque_iterator<Elem> *d, const _Deque_iterator<Elem> *s) throw();
void ScrollConsoleState_clear(void *q) throw();
void deque_destruct_base_ConsoleLine(void *base) throw();
}

template <class T>
struct _Deque_iterator {
    T *_M_cur; T *_M_first; T *_M_last; T **_M_node;
    _Deque_iterator() {}
    _Deque_iterator(const _Deque_iterator &o) { deque_copyIterator_ConsoleLine(this, &o); }
};

struct __true_type {};
inline void __destroy_aux(_Deque_iterator<Elem>, _Deque_iterator<Elem>, __true_type) {}
inline void _Destroy(_Deque_iterator<Elem> __first, _Deque_iterator<Elem> __last)
{
    __destroy_aux(__first, __last, __true_type());
}

template <class T>
struct _Deque_base {
    T **_M_map; int _M_map_size; _Deque_iterator<T> _M_start; _Deque_iterator<T> _M_finish;
    ~_Deque_base() { deque_destruct_base_ConsoleLine(this); }
};
template <class T>
struct deque : _Deque_base<T> {
    ~deque() { _Destroy(this->_M_start, this->_M_finish); }
};
struct Queue {
    int f0, f4;
    deque<Elem> d;
};
void operator delete(void *) throw();
struct Owner { char pad[0x50]; Queue *q; };



extern "C" void ScrollConsole_destruct_base(Owner *o)
{
    Queue *q = o->q;
    if (q) {
        ScrollConsoleState_clear(q);
        q->d.~deque<Elem>();
        operator delete(q);
    }
}
