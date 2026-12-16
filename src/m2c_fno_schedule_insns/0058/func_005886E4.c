/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"

typedef struct { int f0; int f4; } Owner;
typedef struct {
    void *vt;
    u8 pad4[0x179];
    _Bool b17D;
    u8 pad17E[0x16];
    Owner *owner;
    int f198;
    u8 pad19C;
    _Bool b19D;
    u8 pad19E[6];
    int f1A4;
    s16 h1A8;
    s16 h1AA;
    int f1AC;
    int f1B0;
} T;

extern u8 D_006B1ED0[];
void func_0034C9A8(T *, int);

void func_005886E4(T *p, Owner *owner)
{
    func_0034C9A8(p, owner->f4);
    p->owner = owner;
    p->f198 = 0;
    p->vt = D_006B1ED0;
    p->h1AA = -1;
    p->f1A4 = 0;
    p->b17D = 1;
    p->b19D = 1;
    p->h1A8 = -1;
    p->f1AC = 0;
    p->f1B0 = 0;
}
