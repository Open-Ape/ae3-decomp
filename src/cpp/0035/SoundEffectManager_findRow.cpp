#include "common.h"

struct Name { u128 a, b; };
struct Item;

extern "C" s32 SoundResource_findRow(Item *item, Name name) throw();

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    Item *&operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
};
typedef __normal_iterator<Item **> iterator;

inline bool operator!=(const iterator &a, const iterator &b) { return a.base() != b.base(); }

struct Vec {
    Item **_M_start;
    Item **_M_finish;
    Item **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

struct Impl {
    s32 pad0[3];
    Vec items;
    Item *cur;
};

struct Obj {
    Impl *impl;
};

/* Searches all loaded sets of sounds for an effect by name, remembers the set and returns the row of the effect, or 0. */
extern "C" s32 SoundEffectManager_findRow(Obj *self, Name name)
{
    iterator it;
    for (it = self->impl->items.begin(); it != self->impl->items.end(); ++it) {
        s32 r;
        if ((r = SoundResource_findRow(*it, name)) != 0) {
            self->impl->cur = *it;
            return r;
        }
    }
    return 0;
}
