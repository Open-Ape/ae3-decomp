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

extern "C" int operator_delete(void *p);

struct Fn {
    void operator()(void *p)
    {
        operator_delete(p);
    }
};

extern "C" {
void _ZdlPv(void *);
s32 cameras_remove(s32);
void EntityStateMachineHandle_destruct(void *);
void MessagePipe_destruct(void *);
Fn vector_deleteEach_StationCameraEntitySector(iterator, iterator, Fn);
void vector_free_StationCameraEntitySector(s32, s32);
extern void *Entity_vtable;
extern void *StationCameraEntity_vtable;

void StationCameraEntity_delete(StationCameraEntity *self)
{
    s32 begin;
    void *states;

    *(void ***)self = &StationCameraEntity_vtable;
    states = self->states;
    if (states) {
        EntityStateMachineHandle_destruct(states);
        _ZdlPv(states);
    }
    cameras_remove((s32)self->camera);
    cameras_remove((s32)self->secondCamera);
    vector_deleteEach_StationCameraEntitySector(iterator((void **)self->sectors.begin), iterator((void **)self->sectors.end), Fn());
    MessagePipe_destruct(self->messages);
    begin = (s32)self->sectors.begin;
    vector_free_StationCameraEntitySector(begin, (s32)((s32)self->sectors.limit - begin) >> 2);
    *(void ***)self = &Entity_vtable;
    _ZdlPv(self);
}
}
