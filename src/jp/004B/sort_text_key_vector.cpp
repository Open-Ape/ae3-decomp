// std::sort (GCC 3.2 libstdc++), all its parts, for a vector of 32-byte records that begin with their name and are ordered by it.
#ifdef VERSION_SCPS_15096
// The order is std::string(a.name) < std::string(b.name). TextKeyList_sort is the caller; in the later version it sorts
// a deque.
#include "common.h"
typedef int ptrdiff_t;

struct Alloc { Alloc() {} ~Alloc(); char pad; } __attribute__((aligned(16)));
struct String;

extern "C" {
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw(); // string::string(const char *, const allocator &)
void allocator_destruct_Char(Alloc *a) throw();                                   // allocator::~allocator()
s32 string_compare(const String *a, const String *b) throw();            // string::compare(const string &) const
void string_destruct(String *s) throw();                                  // string::~string()
}

inline Alloc::~Alloc() { allocator_destruct_Char(this); }

struct String {
    char *p;
    String(const char *s) { Alloc a; string_constructWithCString(this, s, &a); }
    ~String() { string_destruct(this); }
    s32 compare(const String &o) const { return string_compare(this, &o); }
} __attribute__((aligned(16)));

inline bool operator<(const String &a, const String &b) { return a.compare(b) < 0; }

struct T {
    char name[32];
} __attribute__((aligned(16)));

struct Less {
    bool operator()(const T &a, const T &b) const { return String(a.name) < String(b.name); }
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    typedef T &reference;
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    reference operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator &operator--() { --_M_current; return *this; }
    __normal_iterator operator--(int) { return __normal_iterator(_M_current--); }
    __normal_iterator operator+(const ptrdiff_t &__n) const { return __normal_iterator(_M_current + __n); }
    __normal_iterator operator-(const ptrdiff_t &__n) const { return __normal_iterator(_M_current - __n); }
    const _Iterator &base() const { return _M_current; }
};
template <typename _I>
inline bool operator==(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() == b.base(); }
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }
template <typename _I>
inline bool operator<(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() < b.base(); }
template <typename _I>
inline ptrdiff_t operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }

typedef __normal_iterator<T *> Iter;

extern "C" {
void vector_partialSort_Octaword(Iter first, Iter middle, Iter last, Less comp);                                  // partial_sort
const T &deque_median_Octaword(const T &a, const T &b, const T &c, Less comp);                                 // __median
Iter vector_unguardedPartition_Octaword(Iter first, Iter last, T pivot, Less comp);                                      // __unguarded_partition
void vector_insertionSort_Octaword(Iter first, Iter last, Less comp);                                               // __insertion_sort
void vector_unguardedLinearInsert_Octaword(Iter last, T val, Less comp);                                                    // __unguarded_linear_insert
void vector_sortHeap_Octaword(Iter first, Iter last, Less comp);                                               // sort_heap
void vector_adjustHeap_Octaword(Iter first, ptrdiff_t holeIndex, ptrdiff_t len, T value, Less comp);             // __adjust_heap
void vector_pushHeap_Octaword(Iter first, ptrdiff_t holeIndex, ptrdiff_t topIndex, T value, Less comp);        // __push_heap
T *std_copyBackward_Octaword(const T *first, const T *last, T *result, int);                                       // copy_backward
}

// __introsort_loop
extern "C" void vector_introsortLoop_Octaword(Iter __first, Iter __last, int __depth_limit, Less __comp)
{
    while (__last - __first > 16) {
        if (__depth_limit == 0) {
            vector_partialSort_Octaword(__first, __last, __last, __comp);
            return;
        }
        --__depth_limit;
        Iter __cut = vector_unguardedPartition_Octaword(__first, __last,
                                      T(deque_median_Octaword(*__first, *(__first + (__last - __first) / 2), *(__last - 1), __comp)),
                                      __comp);
        vector_introsortLoop_Octaword(__cut, __last, __depth_limit, __comp);
        __last = __cut;
    }
}

static inline void __unguarded_insertion_sort(Iter __first, Iter __last, Less __comp)
{
    for (Iter __i = __first; __i != __last; ++__i)
        vector_unguardedLinearInsert_Octaword(__i, T(*__i), __comp);
}

// __final_insertion_sort
extern "C" void vector_finalInsertionSort_Octaword(Iter __first, Iter __last, Less __comp)
{
    if (__last - __first > 16) {
        vector_insertionSort_Octaword(__first, __first + 16, __comp);
        __unguarded_insertion_sort(__first + 16, __last, __comp);
    } else
        vector_insertionSort_Octaword(__first, __last, __comp);
}

inline void make_heap(Iter __first, Iter __last, Less __comp)
{
    if (__last - __first < 2) return;
    ptrdiff_t __len = __last - __first;
    ptrdiff_t __parent = (__len - 2) / 2;
    while (true) {
        vector_adjustHeap_Octaword(__first, __parent, __len, T(*(__first + __parent)), __comp);
        if (__parent == 0) return;
        __parent--;
    }
}

inline void __pop_heap(Iter __first, Iter __last, Iter __result, T __value, Less __comp)
{
    *__result = *__first;
    vector_adjustHeap_Octaword(__first, ptrdiff_t(0), ptrdiff_t(__last - __first), __value, __comp);
}

inline void pop_heap(Iter __first, Iter __last, Less __comp)
{
    __pop_heap(__first, __last - 1, __last - 1, T(*(__last - 1)), __comp);
}

// partial_sort
extern "C" void vector_partialSort_Octaword(Iter __first, Iter __middle, Iter __last, Less __comp)
{
    make_heap(__first, __middle, __comp);
    for (Iter __i = __middle; __i < __last; ++__i)
        if (__comp(*__i, *__first))
            __pop_heap(__first, __middle, __i, T(*__i), __comp);
    vector_sortHeap_Octaword(__first, __middle, __comp);
}

template <typename _I>
inline void iter_swap(_I __a, _I __b)
{
    T __tmp = *__a;
    *__a = *__b;
    *__b = __tmp;
}

// __unguarded_partition
extern "C" Iter vector_unguardedPartition_Octaword(Iter __first, Iter __last, T __pivot, Less __comp)
{
    while (true) {
        while (__comp(*__first, __pivot))
            ++__first;
        --__last;
        while (__comp(__pivot, *__last))
            --__last;
        if (!(__first < __last))
            return __first;
        iter_swap(__first, __last);
        ++__first;
    }
}

static inline Iter copy_backward(Iter __first, Iter __last, Iter __result)
{
    return Iter(std_copyBackward_Octaword(__first.base(), __last.base(), __result.base(), 0));
}

// __insertion_sort
extern "C" void vector_insertionSort_Octaword(Iter __first, Iter __last, Less __comp)
{
    if (__first == __last) return;
    for (Iter __i = __first + 1; __i != __last; ++__i) {
        T __val = *__i;
        if (__comp(__val, *__first)) {
            copy_backward(__first, __i, __i + 1);
            *__first = __val;
        } else
            vector_unguardedLinearInsert_Octaword(__i, __val, __comp);
    }
}

// __unguarded_linear_insert
extern "C" void vector_unguardedLinearInsert_Octaword(Iter __last, T __val, Less __comp)
{
    Iter __next = __last;
    --__next;
    while (__comp(__val, *__next)) {
        *__last = *__next;
        __last = __next;
        --__next;
    }
    *__last = __val;
}

// sort_heap
extern "C" void vector_sortHeap_Octaword(Iter __first, Iter __last, Less __comp)
{
    while (__last - __first > 1)
        pop_heap(__first, __last--, __comp);
}

// __adjust_heap
extern "C" void vector_adjustHeap_Octaword(Iter __first, ptrdiff_t __holeIndex, ptrdiff_t __len, T __value, Less __comp)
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
    vector_pushHeap_Octaword(__first, __holeIndex, __topIndex, __value, __comp);
}

// __push_heap
extern "C" void vector_pushHeap_Octaword(Iter __first, ptrdiff_t __holeIndex, ptrdiff_t __topIndex, T __value, Less __comp)
{
    ptrdiff_t __parent = (__holeIndex - 1) / 2;
    while (__holeIndex > __topIndex && __comp(*(__first + __parent), __value)) {
        *(__first + __holeIndex) = *(__first + __parent);
        __holeIndex = __parent;
        __parent = (__holeIndex - 1) / 2;
    }
    *(__first + __holeIndex) = __value;
}
#endif
