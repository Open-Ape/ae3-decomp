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

extern "C" void *navGraph_enemies;
extern "C" void *NavGraph_findTriangle(void *, u128);
extern "C" const char *NavTriangle_getAreaName(void *);
extern "C" void NavWalker_start(void *, void *, const u128 &, f32);

/* After landing or skipping an entrance, records the area and starts the walker if a navigation triangle exists at the
 * puppet's position. */
extern "C" void GroundBehavior_enterMesh(Obj_00177F70 *self)
{
    void *r = NavGraph_findTriangle(navGraph_enemies, self->unk8->unk14->unk40);
    if (r != 0) {
        Data_00177F70 *d = self->unk8;
        Name n = Octaword_fromText(NavTriangle_getAreaName(r));
        Data_00177F70 *e = self->unk8;
        d->name.first = n.first;
        e->unk48 = r;
        u128 pos = e->unk14->unk40;
        d->name.second = n.second;
        NavWalker_start(e->unk4C, r, pos, 5.0f);
    }
}
