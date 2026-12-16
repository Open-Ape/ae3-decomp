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
v4sf func_00196B3C(void *path, s32 i) throw();
u128 func_00195F40(const u128 &a, const u128 &b) throw();
void func_00196C6C(Obj_00196BA4 *self, Node_00196BA4 *n) throw();
}

extern "C" void func_00196BA4(Obj_00196BA4 *self)
{
    self->index = 0;
    {
        Owner_00196BA4 *o = self->owner;
        u128 a = o->nodes[0]->pos;
        u128 b = (u128)func_00196B3C(o->path, 0);
        o->dirA = func_00195F40(a, b);
    }
    {
        Owner_00196BA4 *o = self->owner;
        s32 i = self->index;
        u128 a = o->nodes[i + 1]->pos;
        u128 b = (u128)func_00196B3C(o->path, i + 1);
        o->dirB = func_00195F40(a, b);
    }
    func_00196C6C(self, self->owner->nodes[self->index]);
}
