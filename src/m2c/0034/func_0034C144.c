#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* Partial layouts inferred from the virtual call and hit test. */
typedef struct Obj Obj;
typedef struct { void *pad[2]; s32 (*isA)(Obj *, s128); } ObjVtbl;
struct Obj { ObjVtbl *vt; };
typedef struct { u8 pad[0x470]; u32 flags; } Actor;
typedef struct { u8 pad[0x14]; Actor *actor; } Self;
typedef struct { u8 pad[0x2C]; u8 hit; u8 pad2[3]; } __attribute__((aligned(16))) Hit;

extern s128 D_007128C0;
s32 func_00352E0C(Self *, Obj *, s128 *, s32, s32);
v4sf func_003528CC(Obj *);
void func_0029023C(Hit *, s128, v4sf, s32, s32, s32);

s32 func_0034C144(Self *self, Obj *obj, s128 *pos, s32 arg3)
{
    Hit hit;
    if (!obj->vt->isA(obj, D_007128C0))
        return 0;

    /* matching device: prepare the fifth argument before reloading self. */
    register s32 zero asm("t0") = 0;
    if (!func_00352E0C(self, obj, pos, arg3, zero))
        return 0;
    if (self->actor->flags & 0x80)
        return 1;
    func_0029023C(&hit, *pos, func_003528CC(obj), 0, 2, 0);
    if (hit.hit)
        return 0;
    /* matching device: retain the branch around the successful return. */
    asm("");
    return 1;
}
