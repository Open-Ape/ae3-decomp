#include "common.h"

struct Name { u128 a, b; };
struct Mtx_0017D1F0 { u128 r[4]; };

struct Obj_0017D1F0 {
    void *model;
    s32 index;
    void *unk8;
    bool on;
    u8 padD[3];
    Mtx_0017D1F0 base;
    u8 pad50[0x90 - 0x50];
    s32 unk90;
    bool done;
    u8 pad95[3];
    s32 unk98;
    f32 unk9C;
    u8 padA0[0xB4 - 0xA0];
    u8 link[4];
};

extern "C" {
Name Octaword_fromText(const char *s) throw();
s32 func_00276380(void *m, Name *n, s32 flag) throw();
Mtx_0017D1F0 *func_002764AC(void *m) throw();
void func_00180114(void *link, void *m, s32 *index, s32 flag) throw();
}

extern "C" void func_0017D1F0(Obj_0017D1F0 *self, void *model, const char *name, void *a3, s32 v)
{
    s32 *pi = &self->index;
    self->model = model;
    Name n = Octaword_fromText(name);
    *pi = func_00276380(model, &n, 0);
    if (*pi < 0) {
        self->model = 0;
        return;
    }
    self->unk8 = a3;
    self->on = false;
    Mtx_0017D1F0 *mats = func_002764AC(model);
    self->done = true;
    self->unk90 = v;
    self->unk98 = 0;
    self->unk9C = 0.0f;
    self->base = mats[*pi];
    func_00180114(self->link, model, pi, 1);
}
