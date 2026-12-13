// bool func_00366724(Name n): rejects an all-zero 32-byte name, then walks the global std::vector D_00698198
// (0x50-byte elements, name at +0x30) and erases the first element whose name equals n, returning true; returns
// false if none matches. vector::erase(iterator) is GCC 3.2 libstdc++ inlined: copy(pos + 1, end(), pos) through
// the copy / __copy_ni / __copy_aux chain into the random-access __copy loop, then --_M_finish.
// The name compares are the game's 128-bit equality helpers: pceqw, ppach $zero, nor, sltiu. The one used in the
// loop keeps the low doubleword of the ppach result in a fixed $15 (t7) register variable, like the game's other
// fixed-t7 inline helpers.
#include "common.h"

typedef int ptrdiff_t;
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline s32 Eq128B(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}


static inline s32 Eq128R(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    register u64 lo asm("$15") = w;
    u64 x = ~lo;
    s32 r;
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(x));
    return r;
}
struct Name {
    u128 a, b;
    bool IsZero() const { return Eq128B(a, 0) && Eq128B(b, 0); }
    bool operator==(const Name &o) const { return Eq128R(a, o.a) && Eq128R(b, o.b); }
};

struct Entry50 {
    u128 q0, q1, q2;
    Name name;
};

struct __true_type {};
struct __false_type {};
struct random_access_iterator_tag {};

template <class _Tp> struct __type_traits {
    typedef __false_type has_trivial_assignment_operator;
    typedef __false_type has_trivial_destructor;
};
template <class _It> struct iterator_traits {
    typedef typename _It::value_type value_type;
    typedef typename _It::difference_type difference_type;
    typedef typename _It::iterator_category iterator_category;
};
template <class _Tp> struct iterator_traits<_Tp *> {
    typedef _Tp value_type;
    typedef ptrdiff_t difference_type;
    typedef random_access_iterator_tag iterator_category;
};
template <class _Iter> inline typename iterator_traits<_Iter>::iterator_category __iterator_category(const _Iter &)
{
    return typename iterator_traits<_Iter>::iterator_category();
}
template <class _Iter> inline typename iterator_traits<_Iter>::value_type *__value_type(const _Iter &)
{
    return static_cast<typename iterator_traits<_Iter>::value_type *>(0);
}

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    typedef typename iterator_traits<_Iterator>::iterator_category iterator_category;
    typedef typename iterator_traits<_Iterator>::value_type value_type;
    typedef typename iterator_traits<_Iterator>::difference_type difference_type;
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    value_type &operator*() const { return *_M_current; }
    _Iterator operator->() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator operator+(const difference_type &__n) const { return __normal_iterator(_M_current + __n); }
    const _Iterator &base() const { return _M_current; }
};
template <typename _I>
inline typename __normal_iterator<_I>::difference_type operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return !(a.base() == b.base()); }

template <typename _Iterator> struct _Is_normal_iterator { typedef __false_type _Normal; };
template <typename _Iterator> struct _Is_normal_iterator<__normal_iterator<_Iterator> > { typedef __true_type _Normal; };

typedef __normal_iterator<Entry50 *> iterator;

template <typename _RandomAccessIter, typename _OutputIter>
inline _OutputIter __copy(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result, random_access_iterator_tag)
{
    typedef typename iterator_traits<_RandomAccessIter>::difference_type _Distance;
    for (_Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}
template <typename _InputIter, typename _OutputIter>
inline _OutputIter __copy_aux2(_InputIter __first, _InputIter __last, _OutputIter __result, __false_type)
{ return __copy(__first, __last, __result, __iterator_category(__first)); }
template <typename _InputIter, typename _OutputIter, typename _Tp>
inline _OutputIter __copy_aux(_InputIter __first, _InputIter __last, _OutputIter __result, _Tp *)
{
    typedef typename __type_traits<_Tp>::has_trivial_assignment_operator _Trivial;
    return __copy_aux2(__first, __last, __result, _Trivial());
}
template <typename _InputIter, typename _OutputIter>
inline _OutputIter __copy_ni2(_InputIter __first, _InputIter __last, _OutputIter __result, __true_type)
{ return _OutputIter(__copy_aux(__first, __last, __result.base(), __value_type(__first))); }
template <typename _InputIter, typename _OutputIter>
inline _OutputIter __copy_ni1(_InputIter __first, _InputIter __last, _OutputIter __result, __true_type)
{
    typedef typename _Is_normal_iterator<_OutputIter>::_Normal __Normal;
    return __copy_ni2(__first.base(), __last.base(), __result, __Normal());
}
template <typename _InputIter, typename _OutputIter>
inline _OutputIter copy(_InputIter __first, _InputIter __last, _OutputIter __result)
{
    typedef typename _Is_normal_iterator<_InputIter>::_Normal __Normal;
    return __copy_ni1(__first, __last, __result, __Normal());
}
template <class _Tp> inline void _Destroy(_Tp *__pointer) { __pointer->~_Tp(); }

struct vector {
    Entry50 *_M_start;
    Entry50 *_M_finish;
    Entry50 *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    iterator erase(iterator __position)
    {
        if (__position + 1 != end())
            copy(__position + 1, end(), __position);
        --_M_finish;
        _Destroy(_M_finish);
        return __position;
    }
};

extern "C" {
extern vector D_00698198;
}

extern "C" bool func_00366724(Name n)
{
    if (n.IsZero())
        return false;
    for (iterator it = D_00698198.begin(); it != D_00698198.end(); ++it) {
        if (it->name == n) {
            D_00698198.erase(it);
            return true;
        }
    }
    return false;
}
