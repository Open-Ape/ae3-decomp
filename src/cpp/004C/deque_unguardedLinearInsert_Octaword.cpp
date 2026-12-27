// std::__unguarded_linear_insert<deque<T>::iterator, T> (GCC 3.2 libstdc++ sort), 32-byte elements ordered by
// std::string(name) < std::string(name). deque_decrementIterator_Octaword = _Deque_iterator::operator-- (out-of-line member,
// mangled name mapped in config/cpp_symbols.txt),
// string_constructWithCString = string(const char *, const allocator &), string_compare = string::compare,
// string_destruct = ~string, allocator_destruct_Char = ~allocator.
#include "common.h"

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

struct T {
    char name[32];
} __attribute__((aligned(16)));
inline bool operator<(const T &a, const T &b)
{
    String sa(a.name);
    String sb(b.name);
    return sa < sb;
}

struct _Deque_iterator {
    typedef _Deque_iterator _Self;
    T *_M_cur;
    T *_M_first;
    T *_M_last;
    T **_M_node;
    _Deque_iterator(const _Self &__x)
        : _M_cur(__x._M_cur), _M_first(__x._M_first), _M_last(__x._M_last), _M_node(__x._M_node) {}
    T &operator*() const { return *_M_cur; }
    _Self &operator--();
};

extern "C" void deque_unguardedLinearInsert_Octaword(_Deque_iterator __last, T __val)
{
    _Deque_iterator __next = __last;
    --__next;
    while (__val < *__next) {
        *__last = *__next;
        __last = __next;
        --__next;
    }
    *__last = __val;
}
