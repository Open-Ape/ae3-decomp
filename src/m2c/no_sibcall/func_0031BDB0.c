#include "common.h"

extern f32 D_00635488;

typedef struct Object Object;
typedef struct {
    u8 pad[0x14];
    void (*expire)(Object *);
} Vtbl;
struct Object {
    Vtbl *vt;
    u8 pad[0x14];
    f32 timer;
};

static inline u8 Tick(Object *self)
{
    self->timer -= D_00635488;
    return self->timer < 0.0f;
}

void func_0031BDB0(Object *self)
{
    if (!Tick(self)) {
        self->vt->expire(self);
    }
}
