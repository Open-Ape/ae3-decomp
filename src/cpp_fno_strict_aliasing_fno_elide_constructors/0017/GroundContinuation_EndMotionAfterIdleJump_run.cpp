/* matching device: -fno-strict-aliasing -fno-elide-constructors preserves the instruction order. */
#include "common.h"
#include "name_compare.h"

struct Name {
    struct { u128 a, b; } v;
    bool operator==(const Name &o) const { return sameName(v.a, o.v.a) && sameName(v.b, o.v.b); }
};

struct Thing_0017BA98 {
    u8 pad0[0x20];
    Name name;
    bool Is(const Name &n) const { return sameName(name.v.a, n.v.a) && sameName(name.v.b, n.v.b); }
};
struct Data_0017BA98 {
    u8 pad0[0x10];
    Thing_0017BA98 *unk10;
    void *unk14;
};
struct Obj_0017BA98 {
    u8 pad0[0x8];
    Data_0017BA98 *unk8;
};

extern "C" void *D_00732080;
extern "C" const Name D_006CEFF0;
extern "C" void Puppet_setOptions(void *, void *, s32, s32);
extern "C" void GroundBehavior_enterMesh(Obj_0017BA98 *);

/* When the forward movement ends, queues the motion end options and tries to start navigation only for the spawn
 * variant. */
extern "C" void GroundContinuation_EndMotionAfterIdleJump_run(void *a0, void *a1, Obj_0017BA98 *self)
{
    Puppet_setOptions(self->unk8->unk14, &D_00732080, 0, 0);
    Thing_0017BA98 *t = self->unk8->unk10;
    Name n = D_006CEFF0;
    if (t->Is(n)) {
        GroundBehavior_enterMesh(self);
    }
}
