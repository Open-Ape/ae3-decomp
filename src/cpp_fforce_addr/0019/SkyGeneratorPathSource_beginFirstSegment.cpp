/* matching device: -fforce-addr for instruction scheduling and register allocation. */
#include "common.h"

struct Node_00196BA4 {
    u8 pad[0x30];
    u128 pos;
};
struct Owner_00196BA4 {
    u8 pad0[0x10];
    u8 path[0x87C - 0x10];
    Node_00196BA4 **nodes;
    u8 pad880[0x9A0 - 0x880];
    u128 dirA;
    u128 dirB;
};
struct Obj_00196BA4 {
    u8 pad0[4];
    Owner_00196BA4 *owner;
    u8 pad8[4];
    s32 index;
};

extern "C" {
typedef float v4sf __attribute__((vector_size(16)));
v4sf SkyGenerator_getPathTangent(void *path, s32 i) throw();
u128 skyGenerator_turnToPathDirection(const u128 &a, const u128 &b) throw();
void SkyGeneratorPathSource_runNodeCommands(Obj_00196BA4 *self, Node_00196BA4 *n) throw();
}

/* Sets up the first segment's endpoint rotations and runs the first node's commands when starting or restarting the
 * path. */
extern "C" void SkyGeneratorPathSource_beginFirstSegment(Obj_00196BA4 *self)
{
    self->index = 0;
    {
        Owner_00196BA4 *o = self->owner;
        u128 a = o->nodes[0]->pos;
        u128 b = (u128)SkyGenerator_getPathTangent(o->path, 0);
        o->dirA = skyGenerator_turnToPathDirection(a, b);
    }
    {
        Owner_00196BA4 *o = self->owner;
        s32 i = self->index;
        u128 a = o->nodes[i + 1]->pos;
        u128 b = (u128)SkyGenerator_getPathTangent(o->path, i + 1);
        o->dirB = skyGenerator_turnToPathDirection(a, b);
    }
    SkyGeneratorPathSource_runNodeCommands(self, self->owner->nodes[self->index]);
}
