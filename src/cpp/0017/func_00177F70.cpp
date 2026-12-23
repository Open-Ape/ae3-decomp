#include "common.h"

struct Name { u128 first, second; };
extern "C" Name Octaword_fromText(const char *) throw();

struct Pos_00177F70 {
    u8 pad0[0x40];
    u128 unk40;
};
struct Data_00177F70 {
    u8 pad0[0x14];
    Pos_00177F70 *unk14;
    u8 pad1[0x20 - 0x18];
    Name name;
    u8 pad2[0x48 - 0x40];
    void *unk48;
    void *unk4C;
};
struct Obj_00177F70 {
    u8 pad0[0x8];
    Data_00177F70 *unk8;
};

extern "C" void *D_00647B84;
extern "C" void *func_0021D898(void *, u128);
extern "C" const char *func_0021B500(void *);
extern "C" void func_001863A0(void *, void *, const u128 &, f32);

extern "C" void func_00177F70(Obj_00177F70 *self)
{
    void *r = func_0021D898(D_00647B84, self->unk8->unk14->unk40);
    if (r != 0) {
        Data_00177F70 *d = self->unk8;
        Name n = Octaword_fromText(func_0021B500(r));
        Data_00177F70 *e = self->unk8;
        d->name.first = n.first;
        e->unk48 = r;
        u128 pos = e->unk14->unk40;
        d->name.second = n.second;
        func_001863A0(e->unk4C, r, pos, 5.0f);
    }
}
