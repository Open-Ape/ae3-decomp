#include "common.h"

struct Sub_0010E024 { void *p; void *q; };

struct Ev_0010E024 {
    const void *vt;
    s32 value;
    Sub_0010E024 sub;
    s32 kind;
    f32 y;
    f32 z;
    f32 x;
};

extern "C" {
extern const void *D_006A3AB8;
extern const void *D_006A3638;
void EntityHandle_constructOrEmpty(void *, void *) throw();
void EntityHandle_copy_construct(Sub_0010E024 *s, Sub_0010E024 *o) throw();
void EntityHandle_destruct(Sub_0010E024 *s) throw();
void func_0015DC68(void *slot, Ev_0010E024 *ev) throw();
}

struct List_0010E024 { u8 *items; };

extern "C" void func_0010E024(List_0010E024 *self, f32 x, f32 y, f32 z, void *a1, s32 idx, s32 value, s32 kind)
{
    Ev_0010E024 ev;
    Sub_0010E024 tmp;
    EntityHandle_constructOrEmpty(&tmp, a1);
    ev.value = value;
    ev.vt = &D_006A3AB8;
    EntityHandle_copy_construct(&ev.sub, &tmp);
    ev.kind = kind;
    ev.y = y;
    ev.z = z;
    ev.x = x;
    func_0015DC68(self->items + idx * 4, &ev);
    ev.vt = &D_006A3AB8;
    EntityHandle_destruct(&ev.sub);
    ev.vt = &D_006A3638;
    EntityHandle_destruct(&tmp);
}
