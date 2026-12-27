#include "common.h"
// Clears three global std::vectors (GCC 3.2 libstdc++ erase(begin(), end()) shape): D_00698100 and D_00698110 hold
// the same 32-byte element type (the second instance calls the out-of-line copy / _Destroy, std_copy_Octaword /
// std_destroyRange_Octaword); D_00698178 is a vector<string> (string_assign = string::operator=, string_destruct = ~string).
// Sharing one element type is what lets the scheduler hoist the D_00698110 loads above the D_00698100 store.

typedef s32 ptrdiff_t;

struct Str;
extern "C" s32 string_destruct(Str *a) throw();
extern "C" Str *string_assign(Str *a, const Str *b);
struct Str { char *p; Str &operator=(const Str &o) { return *string_assign(this, &o); } };
struct E32 { u8 b[32]; ~E32() {} };


struct __false_type {};

template <class _Tp>
struct __normal_iterator {
    _Tp *_M_current;
    __normal_iterator() : _M_current(0) {}
    explicit __normal_iterator(_Tp *const &i) : _M_current(i) {}
    _Tp *const &base() const { return _M_current; }
    _Tp &operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
};
template <class _Tp>
inline bool operator!=(const __normal_iterator<_Tp> &a, const __normal_iterator<_Tp> &b)
{
    return a.base() != b.base();
}
template <class _Tp>
inline ptrdiff_t operator-(__normal_iterator<_Tp> a, __normal_iterator<_Tp> b)
{
    return a.base() - b.base();
}

inline void _Destroy(Str *p) { string_destruct(p); }
inline void _Destroy(E32 *p) { p->~E32(); }

template <class I> inline void __destroy_aux(I first, I last, __false_type)
{
    for (; first != last; ++first) _Destroy(&*first);
}
template <class I> inline void _Destroy(I first, I last)
{
    __destroy_aux(first, last, __false_type());
}
template <class T> inline T *__copy(T *first, T *last, T *out)
{
    for (ptrdiff_t n = last - first; n > 0; --n) { *out = *first; ++first; ++out; }
    return out;
}
template <class T>
inline __normal_iterator<T> copy(__normal_iterator<T> first, __normal_iterator<T> last, __normal_iterator<T> out)
{
    return __normal_iterator<T>(__copy(first.base(), last.base(), out.base()));
}

template <class T>
struct vector {
    typedef __normal_iterator<T> iterator;
    T *_M_start, *_M_finish, *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    iterator erase(iterator first, iterator last)
    {
        iterator i(copy(last, end(), first));
        _Destroy(i, end());
        _M_finish = _M_finish - (last - first);
        return first;
    }
    void clear() { erase(begin(), end()); }
};

typedef __normal_iterator<E32> iterT;
extern "C" {
iterT std_copy_Octaword(iterT, iterT, iterT, __false_type);
void std_destroyRange_Octaword(iterT, iterT, __false_type);
}

struct VecT {
    E32 *_M_start, *_M_finish, *_M_end_of_storage;
    iterT begin() { return iterT(_M_start); }
    iterT end() { return iterT(_M_finish); }
    iterT erase(iterT first, iterT last)
    {
        iterT i(std_copy_Octaword(last, end(), first, __false_type()));
        std_destroyRange_Octaword(i, end(), __false_type());
        _M_finish = _M_finish - (last - first);
        return first;
    }
    void clear() { erase(begin(), end()); }
};

extern "C" {
extern vector<E32> D_00698100;
extern VecT D_00698110;
extern vector<Str> D_00698178;
}

/* Forgets the sounds that a film scene plays or mutes, at its start and end. The monkey names for Mesal Gear Solid go
 * too. */
extern "C" void soundFilter_clearLists(void)
{
    D_00698100.clear();
    D_00698110.clear();
    D_00698178.clear();
}
