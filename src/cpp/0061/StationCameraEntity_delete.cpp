#include "game/entity/StationCameraEntity.h"
template <typename _Iterator> class __normal_iterator
{
  protected:
    _Iterator _M_current;

  public:
    __normal_iterator() : _M_current(_Iterator())
    {
    }
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i)
    {
    }
    __normal_iterator &operator++()
    {
        ++_M_current;
        return *this;
    }
    void *&operator*() const
    {
        return *_M_current;
    }
    const _Iterator &base() const
    {
        return _M_current;
    }
};

typedef __normal_iterator<void **> iterator;

inline bool operator!=(const iterator &a, const iterator &b)
{
    return a.base() != b.base();
}

extern "C" int func_0041A3B0(void *p);

struct Fn {
    void operator()(void *p)
    {
        func_0041A3B0(p);
    }
};

extern "C" {
void _ZdlPv(void *);
s32 func_0020B944(s32);
void func_00378B88(void *);
void func_0037D6B8(void *);
Fn func_00612054(iterator, iterator, Fn);
void func_006120A8(s32, s32);
extern void *Entity_vtable;
extern void *StationCameraEntity_vtable;

void StationCameraEntity_delete(StationCameraEntity *self)
{
    s32 begin;
    void *states;

    *(void ***)self = &StationCameraEntity_vtable;
    states = self->states;
    if (states) {
        func_00378B88(states);
        _ZdlPv(states);
    }
    func_0020B944((s32)self->camera);
    func_0020B944((s32)self->secondCamera);
    func_00612054(iterator((void **)self->sectors.begin), iterator((void **)self->sectors.end), Fn());
    func_0037D6B8(self->messages);
    begin = (s32)self->sectors.begin;
    func_006120A8(begin, (s32)((s32)self->sectors.limit - begin) >> 2);
    *(void ***)self = &Entity_vtable;
    _ZdlPv(self);
}
}
