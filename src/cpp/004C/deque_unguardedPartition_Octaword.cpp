// std::__unguarded_partition<deque<T>::iterator, T, Compare> (GCC 3.2 libstdc++ sort), 32-byte elements
// compared by name: std::string(a.name) < std::string(b.name).
// deque_incrementIterator_Octaword = deque iterator operator++, deque_decrementIterator_Octaword = operator--, string_constructWithCString = string(const char *,
// const allocator &), allocator_destruct_Char = ~allocator, string_compare = string::compare, string_destruct = ~string.
#include "common.h"
typedef int ptrdiff_t;

struct T {
    s128 a;
    s128 b;
};

struct Alloc { Alloc() {} ~Alloc(); char pad; } __attribute__((aligned(16)));
struct String;
extern "C" {
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
s32 string_compare(const String *a, const String *b) throw();
s32 string_destruct(String *s) throw();
}
inline Alloc::~Alloc() { allocator_destruct_Char(this); }

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~String() { string_destruct(this); }
    int compare(const String &o) const { return string_compare(this, &o); }
} __attribute__((aligned(16)));
inline bool operator<(const String &a, const String &b) { return a.compare(b) < 0; }

struct Cmp {
    bool operator()(const T &a, const T &b) const {
        String sa((const char *)&a);
        String sb((const char *)&b);
        return sa < sb;
    }
};

template <class _Tp>
struct _Deque_iterator {
    typedef _Deque_iterator _Self;
    typedef _Tp **_Map_pointer;
    _Tp *_M_cur;
    _Tp *_M_first;
    _Tp *_M_last;
    _Map_pointer _M_node;

    _Deque_iterator(const _Self &__x)
        : _M_cur(__x._M_cur), _M_first(__x._M_first), _M_last(__x._M_last), _M_node(__x._M_node) {}
    _Tp &operator*() const { return *_M_cur; }
    void _M_set_node(_Map_pointer __new_node) {
        _M_node = __new_node;
        _M_first = *__new_node;
        _M_last = _M_first + 16;
    }
    _Self &operator++();
    _Self &operator--();
    _Self &dec() {
        if (_M_cur == _M_first) {
            _M_set_node(_M_node - 1);
            _M_cur = _M_last;
        }
        --_M_cur;
        return *this;
    }
    bool operator<(const _Self &__x) const {
        return (_M_node == __x._M_node) ? (_M_cur < __x._M_cur) : (_M_node < __x._M_node);
    }
};
typedef _Deque_iterator<T> Iter;
extern "C" Iter *deque_incrementIterator_Octaword(Iter *it);
extern "C" Iter *deque_decrementIterator_Octaword(Iter *it);
template <> inline Iter &Iter::operator++() { return *deque_incrementIterator_Octaword(this); }
template <> inline Iter &Iter::operator--() { return *deque_decrementIterator_Octaword(this); }

template <class _Tp>
inline void swap(_Tp &__a, _Tp &__b) {
    _Tp __tmp = __a;
    __a = __b;
    __b = __tmp;
}
inline void iter_swap(Iter __a, Iter __b) { swap(*__a, *__b); }

extern "C" Iter deque_unguardedPartition_Octaword(Iter __first, Iter __last, T __pivot, Cmp __comp)
{
    while (true) {
        while (__comp(*__first, __pivot))
            ++__first;
        __last.dec();
        while (__comp(__pivot, *__last))
            --__last;
        if (!(__first < __last))
            return __first;
        iter_swap(__first, __last);
        ++__first;
    }
}
