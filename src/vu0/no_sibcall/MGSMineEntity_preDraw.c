#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct {
    u8 pad0[0x1C4];
    f32 f1C4;
} Owner;

typedef struct {
    u8 pad0[0x30];
    v4sf f30;
    u8 pad40[0x20];
    v4sf f60;
    u8 pad70[8];
    Owner *owner;
} MGSMineEntity;

v4sf func_002EA5F4(void);
f32 func_004748AC(v4sf, v4sf);
void func_00285774(s32, v4sf, f32, MGSMineEntity *, s32);

void MGSMineEntity_preDraw(MGSMineEntity *p)
{
    v4sf d;

    d = __builtin_mips5900_vsub(15, func_002EA5F4(), p->f60, d);
    if (!(func_004748AC(d, d) > 360000.0f)) {
        p->f30 = p->f60;
        func_00285774(4, p->f60, p->owner->f1C4, p, 0);
    }
}
