// Pushes the queue (owner->q, +0x50) back while its rows run past the bottom of the box: walks the std::deque
// counting one line height (+0x40) per entry from top (+0x34) + queue y (+4); when it reaches top + height (+0x3C)
// it moves the queue up one line and walks again. Placeholder names.
// deque_incrementIterator_ConsoleLine = deque<T*> iterator operator++ (out of line), ScrollConsole_getScroll / ScrollConsole_setScroll = get / set the queue's
// x, y (0x7FFFFFFF = keep).
// Shape notes: begin/end build the iterator from the four fields straight off the queue pointer (a copy through a
// reference, or a deque method, keeps &_M_start / &d in a register of its own); the while test goes through a few
// inline layers so it is too big for GCC 3.2 to copy below the loop (retail keeps the test at the top and moves the
// body after the epilogue); y is computed before begin() for the load order.
template <class T> struct _Deque_iterator;
struct Owner;
extern "C" {
_Deque_iterator<int> *deque_incrementIterator_ConsoleLine(_Deque_iterator<int> *it) throw();
void ScrollConsole_getScroll(Owner *o, int *x, int *y) throw();
void ScrollConsole_setScroll(Owner *o, int x, int y) throw();
}

template <class T>
struct _Deque_iterator {
    T *_M_cur; T *_M_first; T *_M_last; T **_M_node;
    _Deque_iterator() : _M_cur(0), _M_first(0), _M_last(0), _M_node(0) {}
    _Deque_iterator(const _Deque_iterator &x)
        : _M_cur(x._M_cur), _M_first(x._M_first), _M_last(x._M_last), _M_node(x._M_node) {}
    _Deque_iterator(T *c, T *f, T *l, T **n) : _M_cur(c), _M_first(f), _M_last(l), _M_node(n) {}
    _Deque_iterator &operator++() { deque_incrementIterator_ConsoleLine(this); return *this; }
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
};
struct Queue {
    int x, y;
    deque<int> d;
    typedef deque<int>::iterator iterator;
    iterator begin() { return iterator(d._M_start._M_cur, d._M_start._M_first, d._M_start._M_last, d._M_start._M_node); }
    iterator end() { return iterator(d._M_finish._M_cur, d._M_finish._M_first, d._M_finish._M_last, d._M_finish._M_node); }
};
struct Owner {
    char pad[0x34];
    int top;          // 0x34
    int pad38;
    int height;       // 0x3C
    int line;         // 0x40
    char pad44[0xC];
    Queue *q;         // 0x50
};

static inline bool ne1(const deque<int>::iterator &a, const deque<int>::iterator &b) { return a != b; }
static inline bool ne2(const deque<int>::iterator &a, const deque<int>::iterator &b) { return ne1(a, b); }
static inline bool ne3(const deque<int>::iterator &a, const deque<int>::iterator &b) { return ne2(a, b); }
extern "C" void ScrollConsole_scrollToEnd(Owner *o)
{
    bool again;
    do {
        again = false;
        deque<int>::iterator it;
        int y = o->top + o->q->y;
        it = o->q->begin();
        while (ne3(it, o->q->end())) {
            y += o->line;
            if (!(y < o->top + o->height)) {
                again = true;
                break;
            }
            ++it;
        }
        if (again) {
            int x, yy;
            ScrollConsole_getScroll(o, &x, &yy);
            yy -= o->line;
            ScrollConsole_setScroll(o, x, yy);
        }
    } while (again);
}
