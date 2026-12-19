#include "common.h"
typedef unsigned int size_t;

namespace std {
void __throw_out_of_range(const char *);
}

extern "C" char D_0071BDA0[];

template <class _Tp>
struct vector {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    size_t size() const { return size_t(_M_finish - _M_start); }
    _Tp &operator[](size_t __n) { return *(_M_start + __n); }
    void _M_range_check(size_t __n) const
    {
        if (__n >= size())
            std::__throw_out_of_range(D_0071BDA0);
    }
    _Tp &at(size_t __n)
    {
        _M_range_check(__n);
        return (*this)[__n];
    }
};

struct Name {
    u128 lo, hi;
};

struct Item {
    u8 pad0[0x10];
    u8 data[1];
};

struct Owner {
    u8 pad0[0xA4];
    vector<Item *> items;
};

extern "C" {
extern const Name D_0071BD80;
s32 func_0037A8AC(s32);
void *func_00271764(void);
void func_003714F4(void *, Name *, void *);
}

/* Passes the name D_0071BD80 and item value >> 8 (vector::at) to func_003714F4 when the key is valid. */
extern "C" void func_0060748C(Owner *self, s32 key, s32, s32 value)
{
    if (func_0037A8AC(key) == 0)
        return;
    s32 index = value >> 8;
    void *target = func_00271764();
    Name name;
    name = D_0071BD80;
    func_003714F4(target, &name, self->items.at(index)->data);
}
