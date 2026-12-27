#include "common.h"

extern "C" u32 strlen(const char *) throw();

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct String { char *p; } __attribute__((aligned(16)));
extern "C" {
extern char D_006DB660[];
extern const char D_0072BFB4;
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_constructCopy(String *s, const String *o) throw();
void string_appendCharsN(String *s, const char *str, u32 n) throw();
void string_Rep_M_destroy(Rep *r, const Alloc *a) throw();
void string_Rep_M_dispose(Rep *r, const Alloc *a) throw();
}

static inline s32 exchange_and_add(s32 *p, s32 v) { s32 r = *p; *p += v; return r; }

struct Rep {
    s32 len, cap, ref;
    void dispose(const Alloc *a) { if (exchange_and_add(&ref, -1) <= 0) string_Rep_M_destroy(this, a); }
};

static inline void destroy_inline(String *s)
{
    Alloc a;
    ((Rep *)s->p - 1)->dispose(&a);
    allocator_destruct_Char(&a);
    allocator_destruct_base_Char(s);
}
static inline void destroy_outline(String *s)
{
    Alloc a;
    string_Rep_M_dispose((Rep *)s->p - 1, &a);
    allocator_destruct_Char(&a);
    allocator_destruct_base_Char(s);
}
static inline void assign(char &c1, const char &c2) { c1 = c2; }
static inline const char *c_str(String *s)
{
    u32 n = ((Rep *)s->p - 1)->len;
    assign(s->p[n], D_0072BFB4);
    return s->p;
}

template <class T> struct _Deque_iterator {
    T *_M_cur; T *_M_first; T *_M_last; T **_M_node;
    _Deque_iterator() : _M_cur(0), _M_first(0), _M_last(0), _M_node(0) {}
    _Deque_iterator(const _Deque_iterator &x)
        : _M_cur(x._M_cur), _M_first(x._M_first), _M_last(x._M_last), _M_node(x._M_node) {}
    _Deque_iterator(T *c, T *f, T *l, T **n) : _M_cur(c), _M_first(f), _M_last(l), _M_node(n) {}
    T &operator*() const { return *_M_cur; }
    void _M_set_node(T **n) { _M_node = n; _M_first = *n; _M_last = _M_first + 0x80; }
    _Deque_iterator &operator++()
    {
        ++_M_cur;
        if (_M_cur == _M_last) {
            _M_set_node(_M_node + 1);
            _M_cur = _M_first;
        }
        return *this;
    }
    bool operator==(const _Deque_iterator &x) const { return _M_cur == x._M_cur; }
    bool operator!=(const _Deque_iterator &x) const { return !(*this == x); }
};
template <class T> struct deque {
    T **_M_map; int _M_map_size; _Deque_iterator<T> _M_start; _Deque_iterator<T> _M_finish;
    typedef _Deque_iterator<T> iterator;
};

struct Box {
    u8 pad48[0x48];
    bool f48;
    u8 pad49[3];
    s32 f4C;
};
struct Queue {
    s32 x, y;
    deque<s32> d;
    s32 f30;
    s32 f34;
    typedef deque<s32>::iterator iterator;
    iterator begin() { return iterator(d._M_start._M_cur, d._M_start._M_first, d._M_start._M_last, d._M_start._M_node); }
    iterator end() { return iterator(d._M_finish._M_cur, d._M_finish._M_first, d._M_finish._M_last, d._M_finish._M_node); }
};
typedef deque<s32>::iterator iter;
static inline bool ne1(const iter &a, const iter &b) { return a != b; }
static inline bool ne2(const iter &a, const iter &b) { return ne1(a, b); }
static inline bool ne3(const iter &a, const iter &b) { return ne2(a, b); }
struct Obj {
    u8 pad0[0x10];
    char name[0x3C];
    s32 f4C;
    Queue *q;
};

extern "C" {
s32 ScrollConsole_setShowFlag(Obj *o, s32 a, s32 b) throw();
s32 scrollConsoles_addNamed(const char *s) throw();
Box *SHandle_h2p(s32 r) throw();
void ScrollConsole_scrollToEnd(Box *b) throw();
void ScrollConsole_addLine(Box *b, s32 v) throw();
}

/* Hides the console and opens a gray copy with all its lines, through which the directional buttons scroll; called
 * when up is pressed on the first controller. */
extern "C" void ScrollConsole_openHistory(Obj *self)
{
    String r;
    ScrollConsole_setShowFlag(self, 1, 0);
    {
        String t;
        Alloc a;
        string_constructWithCString(&t, D_006DB660, &a);
        string_constructCopy(&r, &t);
        string_appendCharsN(&r, self->name, strlen(self->name));
        destroy_inline(&t);
    }
    self->q->f34 = scrollConsoles_addNamed(c_str(&r));
    Box *b = SHandle_h2p(self->q->f34);
    deque<s32>::iterator it;
    b->f48 = true;
    b->f4C = self->f4C;
    it = self->q->begin();
    for (; ne3(it, self->q->end()); ++it) {
        Box *x = SHandle_h2p(self->q->f34);
        ScrollConsole_addLine(x, *it);
    }
    ScrollConsole_scrollToEnd(SHandle_h2p(self->q->f34));
    destroy_outline(&r);
}
