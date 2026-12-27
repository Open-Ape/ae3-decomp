#include "common.h"
typedef unsigned int size_t;

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { size_t len, cap; s32 ref; };
struct String;

extern "C" {
s32 memcmp(const void *a, const void *b, size_t n) throw();
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
}

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

struct StrBase {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
    size_t size() const { return rep()->len; }
    s32 compare(const StrBase &str) const
    {
        size_t size = this->size();
        size_t osize = str.size();
        s32 r = memcmp(p, str.p, min(size, osize));
        if (!r)
            r = size - osize;
        return r;
    }
};

struct String : StrBase {
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose((Rep *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
} __attribute__((aligned(16)));

static inline bool operator==(const StrBase &a, const StrBase &b) { return a.compare(b) == 0; }

template <class T>
struct _Deque_iterator {
    T *_M_cur; T *_M_first; T *_M_last; T **_M_node;
    _Deque_iterator() : _M_cur(0), _M_first(0), _M_last(0), _M_node(0) {}
    _Deque_iterator(T *c, T *f, T *l, T **n) : _M_cur(c), _M_first(f), _M_last(l), _M_node(n) {}
    _Deque_iterator(const _Deque_iterator &x)
        : _M_cur(x._M_cur), _M_first(x._M_first), _M_last(x._M_last), _M_node(x._M_node) {}
    T &operator*() const { return *_M_cur; }
    void _M_set_node(T **n) { _M_node = n; _M_first = *n; _M_last = _M_first + 128; }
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

template <class T>
struct deque {
    typedef _Deque_iterator<T> iterator;
    T **_M_map; int _M_map_size; iterator _M_start; iterator _M_finish;
    iterator begin() { return iterator(_M_start._M_cur, _M_start._M_first, _M_start._M_last, _M_start._M_node); }
    iterator end() { return iterator(_M_finish._M_cur, _M_finish._M_first, _M_finish._M_last, _M_finish._M_node); }
};

template <class I> static inline bool ne1(const I &a, const I &b) { return a != b; }
template <class I> static inline bool ne2(const I &a, const I &b) { return ne1(a, b); }
template <class I> static inline bool ne3(const I &a, const I &b) { return ne2(a, b); }

struct Entry { s32 f0; StrBase name; };
struct Self { deque<Entry *> *list; };

/* Tells whether no file of a group, for example bgm, is waiting to be loaded any more. */
extern "C" bool SoundBdLoader_isGroupDone(Self *self, const char *name)
{
    String s(name);
    deque<Entry *>::iterator it;
    for (it = self->list->begin(); ne3(it, self->list->end()); ++it) {
        if ((*it)->name == s)
            return false;
    }
    return true;
}
