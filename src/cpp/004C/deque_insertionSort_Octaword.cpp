// std::__insertion_sort<deque<T>::iterator, Compare> (GCC 3.2 libstdc++ shape): 32-byte elements, ordered by
// std::string(a.name) < std::string(b.name). deque_advanceIterator_Octaword = iterator::operator+=, deque_incrementIterator_Octaword = operator++,
// deque_decrementIterator_Octaword = operator--, deque_unguardedLinearInsert_Octaword = __unguarded_linear_insert, string_constructWithCString = string(const char *,
// const allocator &), allocator_destruct_Char = ~allocator, string_compare = string::compare, string_destruct = ~string.
// The iterator copy constructor is inline (field assignments in its body) and is emitted out of line as
// deque_copyIterator_Octaword (config/cpp_symbols.txt): GCC 3.2's inliner budget inlines it for the copies made at
// the top level but refuses it inside the copy_backward expansion from the third argument copy on; the extra
// typedef in copy_backward is the one statement that puts the budget over at exactly that point.
// String declares a copy constructor so that it is a BLKmode object in a 16-byte stack slot like retail.
typedef int ptrdiff_t;

struct T {
    char name[32];
} __attribute__((aligned(16)));

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
struct String;
extern "C" {
void allocator_destruct_Char(Alloc *a) throw();
void string_constructWithCString(String *s, const char *p, const Alloc *a) throw();
int string_compare(const String *a, const String *b) throw();
void string_destruct(String *s) throw();
}
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }
struct String {
    char *_M_p;
    String(const char *p, const Alloc &a = Alloc()) { string_constructWithCString(this, p, &a); }
    String(const String &o);
    ~String() { string_destruct(this); }
    int compare(const String &o) const { return string_compare(this, &o); }
};
inline bool operator<(const String &a, const String &b) { return a.compare(b) < 0; }

struct __true_type {};
struct __false_type {};
struct input_iterator_tag {};
struct output_iterator_tag {};
struct forward_iterator_tag : public input_iterator_tag {};
struct bidirectional_iterator_tag : public forward_iterator_tag {};
struct random_access_iterator_tag : public bidirectional_iterator_tag {};

template <class _It> struct iterator_traits {
    typedef typename _It::value_type value_type;
    typedef typename _It::difference_type difference_type;
    typedef typename _It::iterator_category iterator_category;
};
template <class _Iter> inline typename iterator_traits<_Iter>::iterator_category __iterator_category(const _Iter &)
{
    return typename iterator_traits<_Iter>::iterator_category();
}
template <class _Tp> struct __type_traits {
    typedef __false_type has_trivial_assignment_operator;
};
template <typename _Iterator> struct _Is_normal_iterator { typedef __false_type _Normal; };

template <class _Tp, class _Ref, class _Ptr>
struct _Deque_iterator {
    typedef _Deque_iterator<_Tp, _Tp &, _Tp *> iterator;
    typedef random_access_iterator_tag iterator_category;
    typedef _Tp value_type;
    typedef _Ptr pointer;
    typedef _Ref reference;
    typedef ptrdiff_t difference_type;
    typedef _Tp **_Map_pointer;
    typedef _Deque_iterator _Self;

    _Tp *_M_cur;
    _Tp *_M_first;
    _Tp *_M_last;
    _Map_pointer _M_node;

    static ptrdiff_t _S_buffer_size() { return 16; }
    _Deque_iterator(const iterator &__x)
    {
        _M_cur = __x._M_cur;
        _M_first = __x._M_first;
        _M_last = __x._M_last;
        _M_node = __x._M_node;
    }

    reference operator*() const { return *_M_cur; }
    difference_type operator-(const _Self &__x) const
    {
        return difference_type(_S_buffer_size()) * (_M_node - __x._M_node - 1) + (_M_cur - _M_first) +
               (__x._M_last - __x._M_cur);
    }
    _Self &operator++();
    _Self &operator--();
    _Self &operator+=(difference_type __n);
    _Self operator+(difference_type __n) const
    {
        _Self __tmp = *this;
        return __tmp += __n;
    }
    bool operator==(const _Self &__x) const { return _M_cur == __x._M_cur; }
    bool operator!=(const _Self &__x) const { return !(*this == __x); }
};

typedef _Deque_iterator<T, T &, T *> Iter;
struct Cmp {
    bool operator()(const T &a, const T &b) const
    {
        String __a(a.name);
        String __b(b.name);
        return __a < __b;
    }
};

extern "C" {
Iter *deque_incrementIterator_Octaword(Iter *it) throw();
Iter *deque_decrementIterator_Octaword(Iter *it) throw();
Iter *deque_advanceIterator_Octaword(Iter *it, ptrdiff_t n) throw();
void deque_unguardedLinearInsert_Octaword(Iter last, T val, Cmp comp) throw();
}
template <> inline Iter &Iter::operator++() { return *deque_incrementIterator_Octaword(this); }
template <> inline Iter &Iter::operator--() { return *deque_decrementIterator_Octaword(this); }
template <> inline Iter &Iter::operator+=(ptrdiff_t n) { return *deque_advanceIterator_Octaword(this, n); }

template <typename _RandomAccessIter, typename _BidirectionalIter>
inline _BidirectionalIter __copy_backward(_RandomAccessIter __first, _RandomAccessIter __last,
                                          _BidirectionalIter __result, random_access_iterator_tag)
{
    typename iterator_traits<_RandomAccessIter>::difference_type __n;
    for (__n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}

template <typename _BidirectionalIter1, typename _BidirectionalIter2, typename _BoolType>
struct __copy_backward_dispatch {
    static _BidirectionalIter2 copy(_BidirectionalIter1 __first, _BidirectionalIter1 __last,
                                    _BidirectionalIter2 __result)
    {
        return __copy_backward(__first, __last, __result, __iterator_category(__first));
    }
};

template <typename _BI1, typename _BI2>
inline _BI2 __copy_backward_aux(_BI1 __first, _BI1 __last, _BI2 __result)
{
    typedef typename __type_traits<typename iterator_traits<_BI2>::value_type>::has_trivial_assignment_operator _Trivial;
    return __copy_backward_dispatch<_BI1, _BI2, _Trivial>::copy(__first, __last, __result);
}

template <typename _BI1, typename _BI2>
inline _BI2 __copy_backward_output_normal_iterator(_BI1 __first, _BI1 __last, _BI2 __result, __false_type)
{
    return __copy_backward_aux(__first, __last, __result);
}

template <typename _BI1, typename _BI2>
inline _BI2 __copy_backward_input_normal_iterator(_BI1 __first, _BI1 __last, _BI2 __result, __false_type)
{
    typedef typename _Is_normal_iterator<_BI2>::_Normal __Normal;
    return __copy_backward_output_normal_iterator(__first, __last, __result, __Normal());
}

template <typename _BI1, typename _BI2>
inline _BI2 copy_backward(_BI1 __first, _BI1 __last, _BI2 __result)
{
    typedef typename iterator_traits<_BI1>::value_type _ValueType;
    typedef typename _Is_normal_iterator<_BI1>::_Normal __Normal;
    return __copy_backward_input_normal_iterator(__first, __last, __result, __Normal());
}

extern "C" void deque_insertionSort_Octaword(Iter __first, Iter __last, Cmp __comp)
{
    if (__first == __last) return;

    for (Iter __i = __first + 1; __i != __last; ++__i) {
        T __val = *__i;
        if (__comp(__val, *__first)) {
            copy_backward(__first, __i, __i + 1);
            *__first = __val;
        } else
            deque_unguardedLinearInsert_Octaword(__i, __val, __comp);
    }
}
