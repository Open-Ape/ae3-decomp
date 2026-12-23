// Sets a sound source's volume: stores vol and, when the source is idle and its Sg2 handle is live, sends
// clamp(vol * scale * func_00367B04(...) * option("se_volume"), 0, 127) as Sg2 parameter 2.
#include "common.h"

struct Name { u128 a, b; };

extern "C" {
extern void *D_006981A8;
s32 func_00403808(s32 h) throw();
f32 func_00367B04(void *p) throw();
void *func_002716BC(void) throw();
void Octaword_fromText(Name *, const char *s) throw();
s32 func_003713F8(void *, const Name *) throw();
s32 Sg2SepSetParam(s32, s32, s32, s32) throw();
}

struct Obj {
    u8 pad0[0xC];
    u8 busy;
    u8 pad1[0x58 - 0xD];
    f32 scale;
    u8 pad2[0x64 - 0x5C];
    s32 vol;
    s32 handle;
};

extern "C" void func_0035C378(Obj *self, s32 vol)
{
    f32 v;
    f32 g;
    void *obj;
    Name n;
    union { s32 i; f32 f; } u;

    if (self->busy == 0 && func_00403808(self->handle) != 0) {
        v = (f32)vol * self->scale;
        self->vol = vol;
        g = func_00367B04(D_006981A8);
        obj = func_002716BC();
        Octaword_fromText(&n, "se_volume");
        u.i = func_003713F8(obj, &n);
        f32 s = u.f;
        g *= s;
        v *= g;
        Sg2SepSetParam(self->handle, 2, (s32)((v >? 0.0f) <? 127.0f), 0);
    }
}
