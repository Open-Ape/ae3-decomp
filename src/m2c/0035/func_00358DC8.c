#include "common.h"

typedef struct Obj4 {
    void (**vt)(struct Obj4 *);
} Obj4;

typedef struct {
    u8 pad0[4];
    u8 m4[0xC];
    u8 m10[0x110];
    u8 m120[1];
} Obj8;

typedef struct {
    u8 pad0[4];
    Obj4 *m4;
    Obj8 *m8;
} Self;

s32 func_00359430(Obj4 *p);
s32 func_004A0410(void *p);
void func_005B48B0(void *p);
s32 func_005B4A00(void *p);
void func_0041A3B0(void *p);

void func_00358DC8(Self *self)
{
    Obj8 *o;

    if (self->m4 != NULL) {
        func_00359430(self->m4);
        if (self->m4 != NULL) {
            self->m4->vt[7](self->m4);
        }
        self->m4 = NULL;
    }
    o = self->m8;
    if (o != NULL) {
        func_004A0410(o->m120);
        func_005B48B0(o->m10);
        func_005B4A00(o->m4);
        func_0041A3B0(o);
    }
}
