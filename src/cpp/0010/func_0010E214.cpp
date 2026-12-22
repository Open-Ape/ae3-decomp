#include "common.h"

struct Sub_0010E214 { void *p; void *q; };

struct Ev_0010E214 {
    const void *vt;
    s32 value;
    Sub_0010E214 sub;
    s32 a;
    s32 c;
    s32 d;
    s32 b;
};

extern "C" {
extern const void *D_006A3AE8;
extern const void *D_006A3638;
void func_0020B2FC(void *, void *) throw();
void func_0020B350(Sub_0010E214 *s, Sub_0010E214 *o) throw();
void func_0020B3B8(Sub_0010E214 *s) throw();
void func_0015DC68(void *slot, Ev_0010E214 *ev) throw();
}

struct List_0010E214 { u8 *items; };

extern "C" void func_0010E214(List_0010E214 *self, void *a1, s32 idx, s32 value, s32 a, s32 b, s32 c, s32 d)
{
    Ev_0010E214 ev;
    Sub_0010E214 tmp;
    func_0020B2FC(&tmp, a1);
    ev.value = value;
    ev.vt = &D_006A3AE8;
    func_0020B350(&ev.sub, &tmp);
    ev.a = a;
    ev.c = c;
    ev.d = d;
    ev.b = b;
    func_0015DC68(self->items + idx * 4, &ev);
    ev.vt = &D_006A3AE8;
    func_0020B3B8(&ev.sub);
    ev.vt = &D_006A3638;
    func_0020B3B8(&tmp);
}
