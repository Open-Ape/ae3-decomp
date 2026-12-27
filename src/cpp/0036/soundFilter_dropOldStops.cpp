#include "common.h"

struct Entry50 {
    s32 time;
    u8 pad[0x4C];
};

template <class _Tp>
struct __normal_iterator {
    _Tp _M_current;
    __normal_iterator() : _M_current(_Tp()) {}
    explicit __normal_iterator(const _Tp &i) : _M_current(i) {}
    const _Tp &base() const { return _M_current; }
    _Tp operator->() const { return _M_current; }
    __normal_iterator &operator++()
    {
        ++_M_current;
        return *this;
    }
};
template <class _Tp>
inline bool operator!=(const __normal_iterator<_Tp> &a, const __normal_iterator<_Tp> &b)
{
    return a.base() != b.base();
}

typedef __normal_iterator<Entry50 *> iterator;

struct Vec;
extern "C" iterator vector_erase_SoundStopRequest(Vec *v, iterator pos);

struct Vec {
    Entry50 *_M_start;
    Entry50 *_M_finish;
    Entry50 *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    iterator erase(iterator pos) { return vector_erase_SoundStopRequest(this, pos); }
};

extern "C" {
extern s32 D_006980F4;
extern Vec D_00698198;
}

/* Removes requests to stop a sound that no playing sound has taken within five frames. */
extern "C" void soundFilter_dropOldStops(void)
{
    bool erased;
    do {
        iterator it;
        erased = false;
        for (it = D_00698198.begin(); it != D_00698198.end(); ++it) {
            if (it->time + 5 < D_006980F4) {
                D_00698198.erase(it);
                erased = true;
                break;
            }
        }
    } while (erased);
}
