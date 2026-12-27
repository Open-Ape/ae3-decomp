// std::sort(deque<Elem>::iterator, deque<Elem>::iterator, Compare) on o->d (GCC 3.2 libstdc++ shape, placeholder names),
// 32-byte elements, 16 per node. deque_introsortLoop_Octaword = __introsort_loop, deque_finalInsertionSort_Octaword = __final_insertion_sort.
// The iterator copy constructor is a real out-of-line member (_ZN15_Deque_iteratorI4ElemEC1ERKS1_ = 0x004C8C08, in
// config/cpp_symbols.txt). Not inlined, each copy is a plain call that expand_call's sibcall attempt
// re-expands in both passes, which gives retail's forward copy order and the unused 0x20 bytes before each call's
// copies; the inlined __lg loop is "wildly unsafe" and is evaluated first. __last is bound by const reference: its
// address (sp+0x10) is then one pseudo from the first block on, which retail keeps in s3.
typedef int ptrdiff_t;
typedef unsigned int size_t;
struct Elem { int a[8]; };
struct Cmp {};

template <typename _Size>
inline _Size __lg(_Size __n)
{
    _Size __k;
    for (__k = 0; __n != 1; __n >>= 1) ++__k;
    return __k;
}

#ifdef VERSION_SCPS_15096
// std::vector in the Japanese version: vector_introsortLoop_Octaword = __introsort_loop, vector_finalInsertionSort_Octaword = __final_insertion_sort.
template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    ptrdiff_t operator-(const __normal_iterator &__x) const { return _M_current - __x._M_current; }
    bool operator!=(const __normal_iterator &__x) const { return _M_current != __x._M_current; }
};
typedef __normal_iterator<Elem *> It;
extern "C" {
void vector_introsortLoop_Octaword(It first, It last, int depth, Cmp comp) throw();
void vector_finalInsertionSort_Octaword(It first, It last, Cmp comp) throw();
}

template <class _Tp>
struct vector {
    typedef __normal_iterator<_Tp *> iterator;
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};
typedef vector<Elem> Container;

inline void sort(It __first, It __last, Cmp __comp)
{
    if (__first != __last) {
        vector_introsortLoop_Octaword(__first, __last, __lg(__last - __first) * 2, __comp);
        vector_finalInsertionSort_Octaword(__first, __last, __comp);
    }
}
#else
template <class _Tp> struct _Deque_iterator;
extern "C" {
void deque_introsortLoop_Octaword(_Deque_iterator<Elem> first, _Deque_iterator<Elem> last, int depth, Cmp comp) throw();
void deque_finalInsertionSort_Octaword(_Deque_iterator<Elem> first, _Deque_iterator<Elem> last, Cmp comp) throw();
}

template <class _Tp>
struct _Deque_iterator {
    typedef _Deque_iterator _Self;
    typedef ptrdiff_t difference_type;
    typedef _Tp **_Map_pointer;
    static size_t _S_buffer_size() { return 16; }

    _Tp *_M_cur;
    _Tp *_M_first;
    _Tp *_M_last;
    _Map_pointer _M_node;

    _Deque_iterator(const _Self &__x);
    _Deque_iterator(_Tp *c, _Tp *f, _Tp *l, _Map_pointer n) : _M_cur(c), _M_first(f), _M_last(l), _M_node(n) {}
    difference_type operator-(const _Self &__x) const {
        return difference_type(_S_buffer_size()) * (_M_node - __x._M_node - 1) +
            (_M_cur - _M_first) + (__x._M_last - __x._M_cur);
    }
    bool operator==(const _Self &__x) const { return _M_cur == __x._M_cur; }
    bool operator!=(const _Self &__x) const { return !(*this == __x); }
};

template <class _Tp>
struct deque {
    typedef _Deque_iterator<_Tp> iterator;
    _Tp **_M_map;
    size_t _M_map_size;
    iterator _M_start;
    iterator _M_finish;
    iterator begin() { return iterator(_M_start._M_cur, _M_start._M_first, _M_start._M_last, _M_start._M_node); }
    iterator end() { return iterator(_M_finish._M_cur, _M_finish._M_first, _M_finish._M_last, _M_finish._M_node); }
};
typedef _Deque_iterator<Elem> It;
typedef deque<Elem> Container;

inline void sort(It __first, const It &__last, Cmp __comp)
{
    if (__first != __last) {
        deque_introsortLoop_Octaword(__first, __last, __lg(__last - __first) * 2, __comp);
        deque_finalInsertionSort_Octaword(__first, __last, __comp);
    }
}
#endif

struct Owner { Container *d; };

extern "C" void TextKeyList_sort(Owner *o)
{
    sort(o->d->begin(), o->d->end(), Cmp());
}
