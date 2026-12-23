#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

typedef struct Finder Finder;
typedef struct {
    void *pad0;
    void *pad4;
    void *(*find)(Finder *, s128);
} FinderVtbl;
struct Finder {
    FinderVtbl *vtbl;
};

typedef struct {
    u8 pad0[0x14];
    u8 *model;
} Body;

typedef struct {
    u8 pad0[0x14];
    Body *body;
} State_including_for_inrange;

extern s128 D_0071B9C0;
Finder *func_0032D214(void);
void *entities_find_0020B150(const void *);
void func_0037C62C(void *, s128, s128);

/* matching device: ppacw pair packing of a float vector */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline void *Find(void)
{
    Finder *finder = func_0032D214();
    if (finder != NULL) {
        return finder->vtbl->find(finder, D_0071B9C0);
    }
    return NULL;
}

/* Looks up the object named D_0071B9C0 and passes it two points 20 units above the model and its target. */
void State_including_for_inrange_onFirstPreDraw(State_including_for_inrange *self)
{
    if (Find() != NULL) {
        s128 offset = Vec4(0.0f, 20.0f, 0.0f, 0.0f);
        Vec *target = entities_find_0020B150(self->body->model + 0x400);
        Vec to = __builtin_mips5900_vadd(15, target[3], (Vec)offset, target[3]);
        Vec *model = (Vec *)self->body->model;
        Vec from = __builtin_mips5900_vadd(15, model[3], (Vec)offset, model[3]);
        s128 a = (s128)from;
        s128 b = (s128)to;
        func_0037C62C(Find(), a, b);
    }
}
