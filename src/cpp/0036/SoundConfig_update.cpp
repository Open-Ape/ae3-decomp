#include "common.h"

/* GCC 3.2 libstdc++ __normal_iterator / vector, trimmed to what this function uses. */
template <typename _Iterator, typename _Container>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    __normal_iterator operator++(int) { return __normal_iterator(_M_current++); }
    const _Iterator &base() const { return _M_current; }
    typename _Container::reference operator*() const { return *_M_current; }
};

template <typename _IteratorL, typename _IteratorR, typename _Container>
inline bool operator!=(const __normal_iterator<_IteratorL, _Container> &__lhs,
                       const __normal_iterator<_IteratorR, _Container> &__rhs)
{
    return __lhs.base() != __rhs.base();
}

template <class _Tp>
struct _Vector_base {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
};

template <class _Tp>
struct vector : protected _Vector_base<_Tp> {
    typedef _Tp &reference;
    typedef __normal_iterator<_Tp *, vector> iterator;
    iterator begin() { return iterator(this->_M_start); }
    iterator end() { return iterator(this->_M_finish); }
};

struct Item;

struct Inner {
    u8 flag;
    vector<Item *> items; /* 0x04 */
};

struct Obj {
    Inner *inner;
};

extern "C" {
s32 SoundConfig_loadVolumes(Obj *);
s32 SoundConfig_updatePlayerPosition(Obj *);
s32 SoundConfig_updateListener(Obj *);
s32 SoundConfig_updateOutputMode(Obj *);
s32 SoundFader_update(Item *);
}

/* Takes over the options for sound, the position of the player and the fading of the music once per frame. */
extern "C" void SoundConfig_update(Obj *o)
{
    if (!o->inner->flag) {
        SoundConfig_loadVolumes(o);
    }
    SoundConfig_updatePlayerPosition(o);
    SoundConfig_updateListener(o);
    SoundConfig_updateOutputMode(o);
    vector<Item *>::iterator it;
    for (it = o->inner->items.begin(); it != o->inner->items.end(); it++) {
        SoundFader_update(*it);
    }
}
