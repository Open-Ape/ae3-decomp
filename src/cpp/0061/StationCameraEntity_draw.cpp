#include "game/entity/StationCameraEntity.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: ppacw asm helpers, the game's Vec4(x, y, z, w) as in src/m2c/no_sibcall/BreathEntity_draw.c */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    StationCameraEntitySector *&operator*() const { return *_M_current; }
};
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }

typedef __normal_iterator<StationCameraEntitySector **> iterator;

struct vector {
    StationCameraEntitySector **_M_start;
    StationCameraEntitySector **_M_finish;
    StationCameraEntitySector **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

extern "C" {
void EntityTransform_drawBox(void *, u128, s32);
void debugDisplay_beginForced(void);
void debugDisplay_endForced(void);
void StationCameraEntitySector_draw(StationCameraEntitySector *);
}

extern "C" void StationCameraEntity_draw(StationCameraEntity *self)
{
    EntityTransform_drawBox(&self->transform, MakeVec4(1.0f, 1.0f, 0.0f, 1.0f), 0);
    debugDisplay_beginForced();
    debugDisplay_endForced();
    for (iterator it = ((vector &)self->sectors).begin(); it != ((vector &)self->sectors).end(); ++it)
        StationCameraEntitySector_draw(*it);
}
