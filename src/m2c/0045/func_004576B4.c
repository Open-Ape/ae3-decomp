#include "common.h"

typedef struct Obj {
    u8 pad0[0x58];
    s32 mode;
    u8 pad5C[0xE0 - 0x5C];
    s32 idE0;
    u8 padE4[0x194 - 0xE4];
    void *target;
} Obj;

extern char D_006BB290[];
extern s32 func_0010F894(s32);
extern void func_00105710(char *, s32, const char *);
extern void func_00267F8C(void *, char *);
extern void func_00457734(Obj *);
extern void func_00457B44(Obj *);

void func_004576B4(Obj *self)
{
    char buf[0x40];

    switch (self->mode) {
    case 1:
        func_00457734(self);
        break;
    case 2:
        func_00457B44(self);
        break;
    }
    func_00105710(buf, func_0010F894(self->idE0), D_006BB290);
    func_00267F8C(self->target, buf);
}
