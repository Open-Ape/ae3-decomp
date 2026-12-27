/* matching device: --param max-pending-list-length=3 preserves the load order. */
#include "common.h"
#include "name_compare.h"

struct Name {
    struct { u128 a, b; } v;
    bool operator==(const Name &o) const { return sameNameAsm2(v.a, o.v.a) && sameNameAsm2(v.b, o.v.b); }
};

struct Ent_001B4A34 {
    u8 pad0[0x34];
    void *unk34;
};
struct Obj_001B4A34 {
    u8 pad0[0x4];
    Ent_001B4A34 *ent;
};

extern "C" const Name D_006D5750;
extern "C" Name Octaword_fromText(const char *) throw();
extern "C" void *generatorProfile_find(const Name &) throw();

/* Reads from the stage data by which generator profile the elephant makes other enemies. */
extern "C" void ElephantManagerPart_setOptions(Obj_001B4A34 *self, s32 argc, const char **argv)
{
    if (argc != 0) {
        Name n = Octaword_fromText(argv[0]);
        /* matching device: keep the two literal loads on the same base register. */
        const Name *base = &D_006D5750;
        Name lit;
        lit.v.a = ((volatile const u128 *)base)[0];
        lit.v.b = ((volatile const u128 *)base)[1];

        if (n == lit) {
            Ent_001B4A34 *e = self->ent;
            e->unk34 = generatorProfile_find(Octaword_fromText(argv[1]));
        }
    }
}
