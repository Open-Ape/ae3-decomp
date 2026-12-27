#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

struct Entry50 {
    s32 time;
    u8 pad[0xC];
    Name name;
    u8 pad2[0x20];
    bool operator==(const Name &o) const { return sameName(name.a, o.a) && sameName(name.b, o.b); }
};

template <class _Tp>
struct __normal_iterator {
    _Tp _M_current;
    __normal_iterator() : _M_current(_Tp()) {}
    explicit __normal_iterator(const _Tp &i) : _M_current(i) {}
    const _Tp &base() const { return _M_current; }
    _Tp operator->() const { return _M_current; }
    Entry50 &operator*() const { return *_M_current; }
    __normal_iterator &operator++()
    {
        ++_M_current;
        return *this;
    }
    __normal_iterator operator++(int) { return __normal_iterator(_M_current++); }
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
extern Vec D_00698198;
}

/* Tells a playing sound whether a script wants to stop sounds of its name, and removes that request. */
extern "C" bool soundFilter_takeSoundStop(Name n)
{
    for (iterator it = D_00698198.begin(); it != D_00698198.end(); it++) {
        if (*it == n) {
            D_00698198.erase(it);
            return true;
        }
    }
    return false;
}
