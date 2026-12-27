/* matching device: -Os -G0 -fforce-addr preserves the instruction order and register allocation. */
#include "common.h"
#include "name_compare.h"


struct Name { u128 a, b; };
struct Item { u8 pad[16]; Name key; };

template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    _Ref operator*() const { return *_M_current; }
};
template <typename _IL, typename _IR, typename _RL, typename _RR>
inline int operator-(const __normal_iterator<_IL, _RL> &a, const __normal_iterator<_IR, _RR> &b) { return a.base() - b.base(); }
typedef __normal_iterator<Item **, Item *&> iterator;
typedef __normal_iterator<Item *const *, Item *const &> const_iterator;

struct Vec {
    Item **_M_start;
    Item **_M_finish;
    Item **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    const_iterator begin() const { return const_iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    const_iterator end() const { return const_iterator(_M_finish); }
    u32 size() const { return u32(end() - begin()); }
    Item *&operator[](u32 n) { return *(begin() + n); }
};

extern "C" Vec D_00647A78;

/* matching device: packed equality on each half of a name. */
static inline bool same(const Name &x, const Name &y)
{
    return sameName(x.a, y.a) && sameName(x.b, y.b);
}

/* Camera with the given name, or 0; for example the camera of the player. */
extern "C" Item *cameras_find(const Name &key)
{
    for (iterator it = D_00647A78.begin(); it.base() != D_00647A78.end().base(); ++it) {
        Item *item = *it;
        if (same(item->key, key))
            return item;
    }
    return 0;
}
