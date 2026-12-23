#include "game/entity/ReviveEntity.h"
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

typedef simd::Octaword Name;

struct Item {
    u8 pad0[0x10];
    u8 data[1];
};

extern "C" {
extern const Name D_0071BD80;
s32 func_0037A8AC(Entity *);
void *func_00271764(void);
void func_003714F4(void *, Name *, void *);
}

/* Passes the name D_0071BD80 and item shape >> 8 (vector::at) to func_003714F4 when the player touches it. */
extern "C" void ReviveEntity_onTouch(ReviveEntity *self, Entity *other, s32, s32 shape)
{
    if (func_0037A8AC(other) == 0)
        return;
    s32 index = shape >> 8;
    void *target = func_00271764();
    Name name;
    name = D_0071BD80;
    func_003714F4(target, &name, ((vector<Item *> &)self->begin).at(index)->data);
}
