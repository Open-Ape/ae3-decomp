// ScrollConsole_addLine: adds a copy of a string to the owner's message queue (std::deque<char *> at +0x50 +8, count at
// +0x40) when debug output is on, then drops the oldest lines while the queue holds more than owner->max (+0)
// lines, moving the queue down one line height (+0x40) for each dropped line. Placeholder names.
// operator_newArray / operator_deleteArray = allocate / free, deque_pushBackAux_ConsoleLine = deque _M_push_back_aux,
// deque_popFrontAux_ConsoleLine = deque _M_pop_front_aux, ScrollConsole_getScroll / ScrollConsole_setScroll = get / set the queue's x, y.
// Shape notes (same queue as ScrollConsole_scrollToEnd): push / begin / pop work on the deque's fields straight off the queue
// pointer (a deque method keeps &d in a register of its own and addresses the fields from it); push takes &d
// first so it is computed before the test like retail; size goes through two inline layers so the loop test is
// not copied below the loop (retail keeps it at the top and puts the body after the epilogue); begin builds the
// iterator with the 4-field constructor.
typedef unsigned int size_t;
typedef int ptrdiff_t;
typedef unsigned char u8;

template <class _Tp> struct deque;
struct Owner;
extern "C" {
size_t strlen(const char *s);
char *strcpy(char *d, const char *s);
char *operator_newArray(size_t n);
void operator_deleteArray(void *p);
void deque_pushBackAux_ConsoleLine(deque<char *> *d, char *const &t);
void deque_popFrontAux_ConsoleLine(deque<char *> *d);
void ScrollConsole_getScroll(Owner *o, int *x, int *y);
void ScrollConsole_setScroll(Owner *o, int x, int y);
extern u8 preference_scroll_console;
extern u8 preference_hideAll;
extern u8 D_0063F8E8;
}

inline void *operator new(size_t, void *__p) throw() { return __p; }
template <class _T1, class _T2>
inline void _Construct(_T1 *__p, const _T2 &__value) { new ((void *)__p) _T1(__value); }
template <class _Tp> inline void _Destroy(_Tp *) {}

template <class _Tp>
struct _Deque_iterator {
    typedef _Tp **_Map_pointer;
    typedef _Deque_iterator _Self;
    _Tp *_M_cur;
    _Tp *_M_first;
    _Tp *_M_last;
    _Map_pointer _M_node;
    _Deque_iterator(_Tp *c, _Tp *f, _Tp *l, _Map_pointer n) : _M_cur(c), _M_first(f), _M_last(l), _M_node(n) {}
    _Tp &operator*() const { return *_M_cur; }
    static size_t _S_buffer_size() { return 128; }
    ptrdiff_t operator-(const _Self &__x) const {
        return ptrdiff_t(_S_buffer_size()) * (_M_node - __x._M_node - 1) + (_M_cur - _M_first) + (__x._M_last - __x._M_cur);
    }
};

template <class _Tp>
struct deque {
    typedef _Deque_iterator<_Tp> iterator;
    _Tp **_M_map;
    size_t _M_map_size;
    iterator _M_start;
    iterator _M_finish;
    size_t size() const { return _M_finish - _M_start; }
};

struct Queue {
    int x, y;
    deque<char *> d;
    int pad30[4];
    int count; // 0x40
    typedef deque<char *>::iterator iterator;
    void push_back(char *const &__t) {
        deque<char *> *dp = &d;
        count++;
        if (d._M_finish._M_cur != d._M_finish._M_last - 1) {
            _Construct(d._M_finish._M_cur, __t);
            ++d._M_finish._M_cur;
        } else
            deque_pushBackAux_ConsoleLine(dp, __t);
    }
    size_t size() { return d.size(); }
    iterator begin() { return iterator(d._M_start._M_cur, d._M_start._M_first, d._M_start._M_last, d._M_start._M_node); }
    char *&front() { return *begin(); }
    void pop_front() {
        if (d._M_start._M_cur != d._M_start._M_last - 1) {
            _Destroy(d._M_start._M_cur);
            ++d._M_start._M_cur;
        } else
            deque_popFrontAux_ConsoleLine(&d);
    }
};
struct Owner {
    size_t max;       // 0x00
    int pad4[15];
    int line;         // 0x40
    int pad44[3];
    Queue *q;         // 0x50
};

static inline u8 enabled()
{
    u8 r = 0;
    if (preference_scroll_console) r = !preference_hideAll;
    return r;
}

static inline size_t size1(Owner *o) { return o->q->size(); }
static inline size_t size2(Owner *o) { return size1(o); }

extern "C" void ScrollConsole_addLine(Owner *o, const char *s)
{
    if (enabled() && D_0063F8E8) {
        char *p = operator_newArray(strlen(s) + 8);
        strcpy(p, s);
        o->q->push_back(p);
        while (o->max < size2(o)) {
            char *f = o->q->front();
            if (f) operator_deleteArray(f);
            o->q->pop_front();
            int x, y;
            ScrollConsole_getScroll(o, &x, &y);
            y += o->line;
            ScrollConsole_setScroll(o, x, y);
        }
    }
}
