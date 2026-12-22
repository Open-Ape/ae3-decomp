#include "common.h"

typedef struct { int prec; int width; enum fmt { F_X = 0x1002 } flags; int exc; char pad[0x90]; void *a0; int a4; char loc[4]; } IOS;
void func_004165C0(void *); void func_00416C90(void *, void *); void func_00416420(void *);
void func_00415388(IOS *arg0) {
    char sp[0x10];
    arg0->prec = 6; arg0->flags = 0x1002; arg0->width = 0; arg0->exc = 0; arg0->a0 = 0; arg0->a4 = 0;
    func_004165C0(sp);
    func_00416C90(arg0->loc, sp);
    func_00416420(sp);
}
