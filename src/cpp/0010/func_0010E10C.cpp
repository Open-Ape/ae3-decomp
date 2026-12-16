#include "common.h"

struct Sub_0010E10C { void *p; void *q; };

struct Ev_0010E10C {
    const void *vt;
    s32 value;
    Sub_0010E10C sub;
    s32 a;
    s32 b;
    f32 d;
    f32 e;
    f32 c;
};

extern "C" {
extern const void *D_006A3A88;
extern const void *D_006A3638;
void func_0020B2FC(Sub_0010E10C *s, void *obj) throw();
void func_0020B350(Sub_0010E10C *s, Sub_0010E10C *o) throw();
void func_0020B3B8(Sub_0010E10C *s) throw();
void func_0015DC68(void *slot, Ev_0010E10C *ev) throw();
}

struct List_0010E10C { u8 *items; };

extern "C" void func_0010E10C(List_0010E10C *self, void *a1, s32 idx, s32 value, s32 a, s32 b, s32 c, s32 d, s32 e)
{
    Ev_0010E10C ev;
    Sub_0010E10C tmp;
    func_0020B2FC(&tmp, a1);
    ev.value = value;
    ev.vt = &D_006A3A88;
    func_0020B350(&ev.sub, &tmp);
    ev.a = a;
    ev.b = b;
    ev.c = c;
    int offset = idx * 4;
    ev.d = d;
    ev.e = e;
    func_0015DC68(self->items + offset, &ev);
    ev.vt = &D_006A3A88;
    func_0020B3B8(&ev.sub);
    ev.vt = &D_006A3638;
    func_0020B3B8(&tmp);
}
