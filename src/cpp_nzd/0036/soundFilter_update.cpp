#include "common.h"

typedef s32 ptrdiff_t;
struct T32 { u8 b[32]; };

template <class _Tp>
struct __normal_iterator {
    _Tp _M_current;
    __normal_iterator() : _M_current(_Tp()) {}
    explicit __normal_iterator(const _Tp &i) : _M_current(i) {}
    const _Tp &base() const { return _M_current; }
    __normal_iterator operator-(const ptrdiff_t &n) const { return __normal_iterator(_M_current - n); }
};
template <class _Tp>
inline ptrdiff_t operator-(const __normal_iterator<_Tp> &a, const __normal_iterator<_Tp> &b)
{
    return a.base() - b.base();
}

typedef __normal_iterator<T32 *> iterator;
struct __false_type {};

extern "C" {
iterator std_copy_Octaword(iterator, iterator, iterator, __false_type);
void std_destroyRange_Octaword(iterator, iterator, __false_type);
void soundFilter_dropOldStops(void);
}

struct Vec {
    T32 *_M_start;
    T32 *_M_finish;
    T32 *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    iterator erase(iterator first, iterator last)
    {
        iterator i(std_copy_Octaword(last, end(), first, __false_type()));
        std_destroyRange_Octaword(i, end(), __false_type());
        _M_finish = _M_finish - (last - first);
        return first;
    }
    void clear() { erase(begin(), end()); }
};

extern "C" {
extern u8 D_006980F0;
extern s32 D_006980F4;
extern s32 D_006980F8;
extern Vec D_00698120[];
}

/* Works once per frame: forgets the sounds that were played seven frames ago and requests to stop sounds that are too
 * old. */
extern "C" void soundFilter_update(void)
{
#ifdef VERSION_SCPS_15096
    s32 idx = ++D_006980F4 % 7;
    D_006980F8++;
    D_00698120[idx].clear();
    soundFilter_dropOldStops();
#else
    if (D_006980F0) {
        s32 idx = ++D_006980F4 % 7;
        D_006980F8++;
        D_00698120[idx].clear();
        soundFilter_dropOldStops();
    }
#endif
}
