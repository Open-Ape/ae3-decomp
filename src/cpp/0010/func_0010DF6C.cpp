#include "common.h"

struct Str_0010DF6C {
    u8 pad[0x8];
};
struct Ev_0010DF6C {
    void *vt;
    s32 unk4;
    Str_0010DF6C str;
    s32 unk10;
};
struct Self_0010DF6C {
    void **items;
};

extern "C" void *D_006A3B18;
extern "C" void *D_006A3638;
extern "C" void EntityHandle_constructOrEmpty(Str_0010DF6C *, void *) throw();
extern "C" void EntityHandle_copy_construct(Str_0010DF6C *, Str_0010DF6C *) throw();
extern "C" void EntityHandle_destruct(Str_0010DF6C *) throw();
extern "C" void func_0015DC68(void **, Ev_0010DF6C *) throw();

extern "C" void func_0010DF6C(Self_0010DF6C *self, void *a1, s32 idx, s32 kind, s32 arg)
{
    Ev_0010DF6C e;
    Str_0010DF6C s;
    EntityHandle_constructOrEmpty(&s, a1);
    e.unk4 = kind;
    e.vt = &D_006A3B18;
    EntityHandle_copy_construct(&e.str, &s);
    e.unk10 = arg;
    func_0015DC68(&self->items[idx], &e);
    e.vt = &D_006A3B18;
    EntityHandle_destruct(&e.str);
    e.vt = &D_006A3638;
    EntityHandle_destruct(&s);
}
