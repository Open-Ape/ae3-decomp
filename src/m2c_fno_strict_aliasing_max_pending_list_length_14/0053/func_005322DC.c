#include "common.h"

extern char D_006B01E0[];
extern char D_006B01F8[];

/* Subobject boundaries inferred from the three initializer calls. */
typedef struct S005322DC {
    void *vt;
    u8 b4;
    u8 b5;
    u8 pad6[2];
    s32 x8;
    u8 bC;
    u8 padD[0x37];
    u8 b44;
    u8 pad45[3];
    s32 x48;
    s32 x4C;
    void *vt50;
    void *p54;
    u8 pad58[0x14];
    s32 x6C;
} S005322DC;

void func_00532508(void *, void *);
void func_00532574(void *, void *, void *);
void func_00532610(void *, void *);

/* matching device: -fno-strict-aliasing and --param max-pending-list-length=14
 * keep the prologue and field stores in order. */
void func_005322DC(S005322DC *p) {
    p->vt = D_006B01E0;
    p->x4C = -1;
    p->b4 = 0;
    p->vt50 = D_006B01F8;
    /* matching device: keep the byte clear ahead of the subobject pointer store. */
    asm("" : "+m"(p->b4));
    p->p54 = (u8 *)p + 0x20;
    p->b5 = 0;
    p->x6C = 0x80000000;
    p->x8 = 0;
    p->bC = 0;
    p->b44 = 0;
    p->x48 = 0;
    func_00532508((u8 *)p + 0x70, (u8 *)p + 0x20);
    func_00532574((u8 *)p + 0x140, (u8 *)p + 0x70, (u8 *)p + 0x20);
    func_00532610((u8 *)p + 0x2E0, (u8 *)p + 0x140);
}
