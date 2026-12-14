#include "common.h"

typedef struct {
    u8 pad[0x70];
    s32 i70;
    f32 f74;
    u8 pad1[0x80 - 0x78];
    u128 q80;
    u128 q90;
    u128 qA0;
    f32 fB0;
    f32 fB4;
    u8 pad2[0xBC - 0xB8];
    f32 fBC;
    f32 fC0;
    f32 fC4;
    u8 pad3[0x478 - 0xC8];
    u8 b478;
    u8 pad4[0x770 - 0x479];
    u128 q770;
} Body;

typedef struct {
    void *vt;
    u8 pad[0x20 - 4];
    Body *body;
    u8 pad2[0x38 - 0x24];
    _Bool b38;
} Obj;

extern u8 D_006B3868[];
extern u8 D_006B1BC0[];
void func_00344728(Body *);
void func_00351358(Obj *);

void func_005AFCC4(Obj *self)
{
    Body *b;

    self->vt = D_006B3868;
    b = self->body;
    b->f74 = 0;
    b->i70 = 0;
    b->q80 = 0;
    b->qA0 = 0;
    b->q90 = 0;
    b->q770 = 0;
    b->fBC = b->f74;
    b->fC4 = b->f74;
    b->fC0 = b->f74;
    b->fB4 = b->f74;
    b->fB0 = b->f74;
    if (self->b38) {
        b->b478 = 1;
    }
    func_00344728(b);
    self->vt = D_006B1BC0;
    func_00351358(self);
}
