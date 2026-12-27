#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    _Ref operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
};
template <typename _I, typename _R>
inline bool operator!=(const __normal_iterator<_I, _R> &a, const __normal_iterator<_I, _R> &b) { return a.base() != b.base(); }
typedef __normal_iterator<Name **, Name *&> iterator;

struct Vec_00519C1C {
    Name **_M_start;
    Name **_M_finish;
    Name **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

struct Obj_00519C1C {
    u8 pad0[0xC];
    Vec_00519C1C names;
};

/* Searches the zone with a name and returns its number, or -1. */
extern "C" s32 SceneZonesImpl_findIndex(Obj_00519C1C *self, const Name &key)
{
    s32 i = 0;
    for (iterator it = self->names.begin(); it != self->names.end(); ++it) {
        if (**it == key) {
            return i;
        }
        i++;
    }
    return -1;
}
