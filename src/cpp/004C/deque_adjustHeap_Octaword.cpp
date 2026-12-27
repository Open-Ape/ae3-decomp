// std::__adjust_heap(deque<T>::iterator first, holeIndex, len, T value, Comp comp) (GCC 3.2 libstdc++ shape);
// T is a 32-byte record whose leading bytes are a C string; Comp orders by std::string(name).
// deque_advanceIterator_Octaword = deque iterator operator+=, deque_pushHeap_Octaword = __push_heap.
#include "common.h"
typedef int ptrdiff_t;

struct Alloc { Alloc() {} ~Alloc(); char pad; } __attribute__((aligned(16)));
struct String;

extern "C" {
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
s32 string_compare(const String *a, const String *b) throw();
s32 string_destruct(String *s) throw();
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~String() { string_destruct(this); }
} __attribute__((aligned(16)));

inline Alloc::~Alloc() { allocator_destruct_Char(this); }
inline bool operator<(const String &a, const String &b) { return string_compare(&a, &b) < 0; }

struct T {
    char name[32];
} __attribute__((aligned(16)));

struct Comp {
    bool operator()(const T &a, const T &b) const {
        String sa(a.name);
        String sb(b.name);
        return sa < sb;
    }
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

typedef _Deque_iterator<T> iterator;

extern "C" iterator *deque_advanceIterator_Octaword(iterator *it, ptrdiff_t n);
template <>
inline iterator &iterator::operator+=(difference_type __n) {
    return *deque_advanceIterator_Octaword(this, __n);
}

extern "C" void deque_pushHeap_Octaword(iterator __first, ptrdiff_t __holeIndex, ptrdiff_t __topIndex, T __value, Comp __comp);

extern "C" void deque_adjustHeap_Octaword(iterator __first, ptrdiff_t __holeIndex, ptrdiff_t __len, T __value, Comp __comp)
{
    ptrdiff_t __topIndex = __holeIndex;
    ptrdiff_t __secondChild = 2 * __holeIndex + 2;
    while (__secondChild < __len) {
        if (__comp(*(__first + __secondChild), *(__first + (__secondChild - 1))))
            __secondChild--;
        *(__first + __holeIndex) = *(__first + __secondChild);
        __holeIndex = __secondChild;
        __secondChild = 2 * (__secondChild + 1);
    }
    if (__secondChild == __len) {
        *(__first + __holeIndex) = *(__first + (__secondChild - 1));
        __holeIndex = __secondChild - 1;
    }
    deque_pushHeap_Octaword(__first, __holeIndex, __topIndex, __value, __comp);
}
