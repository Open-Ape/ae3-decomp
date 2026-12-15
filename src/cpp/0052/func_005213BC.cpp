#include "common.h"

struct Item {
    u8 pad0[0x24];
    s32 index;
};

struct Slot {
    void *handler;
    u8 pad4[0xC];
};

template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    _Ref operator*() const { return *_M_current; }
};

struct Table {
    Slot *_M_start;
    __normal_iterator<Slot *, Slot &> begin() { return __normal_iterator<Slot *, Slot &>(_M_start); }
    Slot &operator[](u32 n) { return *(begin() + n); }
};

extern "C" {
extern u8 D_006EE7C8[];
void func_00521F10(void *, Item *const &);
}

struct Obj {
    s32 pad0;
    Table *table;
    s32 pad8;
    u8 list[4];
};

extern "C" void func_005213BC(Obj *self, s32 unused, Item *item)
{
    func_00521F10(self->list, item);
    (*self->table)[item->index].handler = D_006EE7C8;
}
