#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001BB458();                 /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
s128 *func_002BA170();                              /* extern */
M2C_UNK func_002BB03C();                    /* extern */
M2C_UNK func_002BB0A8();                         /* extern */
s32 func_002BB0D0();                                /* extern */
void func_0036D498(void *);
s128 *func_0041B800();                       /* extern */
extern M2C_UNK D_006D64A0;

typedef struct {
    void *f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    void ****f14;
} Obj_func_001BB558;

void func_001BB558(Obj_func_001BB558 **arg0, s32 arg1, s32 arg2) {
    void ****q;
    Obj_func_001BB558 *r;
    Obj_func_001BB558 *p;

    *arg0 = 0;
    if (arg1 == 0) {
        return;
    }
    func_002BB03C(arg1, arg2);
    p = (Obj_func_001BB558 *)func_0041B800(0x18);
    q = (void ****)func_002BA170();
    func_0036D498(&p->f10);
    p->f14 = q;
    p->f0 = arg0;
    *arg0 = p;
    p->f8 = func_002BB0D0();
    r = *arg0;
    r->f4 = ((s32 (*)(void *, s32, void *))**r->f14)(r->f14, r->f8 * 0xB0, &D_006D64A0);
    func_001BB458(*arg0, arg1);
    func_001BB3EC(*arg0);
    func_002BB0A8(arg1);
}
