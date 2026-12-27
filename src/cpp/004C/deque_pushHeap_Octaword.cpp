// std::__push_heap(first, holeIndex, topIndex, value, comp) on a std::deque<T> (GCC 3.2 libstdc++ shape),
// placeholder names. deque_advanceIterator_Octaword = _Deque_iterator<T>::operator+=, string_constructWithCString = std::string(const char *,
// const allocator &), allocator_destruct_Char = ~allocator, string_compare = std::string::compare, string_destruct = ~string.
#include "common.h"
typedef int ptrdiff_t;

struct Alloc { Alloc() {} ~Alloc(); char pad; } __attribute__((aligned(16)));
struct String;

extern "C" {
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
int string_compare(const String *a, const String *b) throw();
void string_destruct(String *s) throw();
}

inline Alloc::~Alloc() { allocator_destruct_Char(this); }

struct String {
    char *p;
    String(const char *s) { Alloc a; string_constructWithCString(this, s, &a); }
    ~String() { string_destruct(this); }
    int compare(const String &o) const { return string_compare(this, &o); }
} __attribute__((aligned(16)));

inline bool operator<(const String &a, const String &b) { return a.compare(b) < 0; }

struct T {
    char name[16];
    s32 v[4];
} __attribute__((aligned(16)));

struct Less {
    bool operator()(const T &x, const T &y) const { return String(x.name) < String(y.name); }
};

template <class _Tp>
struct _Deque_iterator {
    typedef _Deque_iterator _Self;
    typedef ptrdiff_t difference_type;
    typedef _Tp **_Map_pointer;

    _Tp *_M_cur;
    _Tp *_M_first;
    _Tp *_M_last;
    _Map_pointer _M_node;

    _Deque_iterator(const _Self &__x)
        : _M_cur(__x._M_cur), _M_first(__x._M_first), _M_last(__x._M_last), _M_node(__x._M_node) {}
    _Tp &operator*() const { return *_M_cur; }
    _Self &operator+=(difference_type __n);
    _Self operator+(difference_type __n) const {
        _Self __tmp = *this;
        return __tmp += __n;
    }
};

extern "C" _Deque_iterator<T> *deque_advanceIterator_Octaword(_Deque_iterator<T> *it, ptrdiff_t n);
template <>
inline _Deque_iterator<T> &_Deque_iterator<T>::operator+=(difference_type __n) {
    return *deque_advanceIterator_Octaword(this, __n);
}

extern "C" void deque_pushHeap_Octaword(_Deque_iterator<T> __first, int __holeIndex, int __topIndex, T __value, Less __comp)
{
    int __parent = (__holeIndex - 1) / 2;
    while (__holeIndex > __topIndex && __comp(*(__first + __parent), __value)) {
        *(__first + __holeIndex) = *(__first + __parent);
        __holeIndex = __parent;
        __parent = (__holeIndex - 1) / 2;
    }
    *(__first + __holeIndex) = __value;
}
