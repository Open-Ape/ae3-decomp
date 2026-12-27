#include "common.h"

extern f32 game_pictureTime;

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
    self->timer -= game_pictureTime;
    return self->timer < 0.0f;
}

/* Shortens the remaining life of an attack by one frame; as long as it lives, a virtual function of it is called. */
void HitTest_countDown(Object *self)
{
    if (!Tick(self)) {
        self->vt->expire(self);
    }
}
