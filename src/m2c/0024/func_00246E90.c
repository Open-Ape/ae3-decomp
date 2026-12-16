#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    u8 c;
} Unk007725E0;

typedef struct {
    void *vt;
    s32 p;
    s32 x;
    s32 y;
} Unk007725D0;

typedef struct {
    void *vt;
} Functor;

extern s8 D_0072D420;
extern s8 D_0072D428;
extern Unk007725E0 D_007725E0;
extern Unk007725D0 D_007725D0;
extern u8 D_006AEFD0[];
extern u8 D_006AF000[];
extern char D_006EA788[];
extern char D_006EA750[];

void func_00505B90(void *);
void func_00505BD4(void *);
void func_0036D8C8(void *, void *);
void func_0036D7FC(void *);
s32 func_0036EDAC(s32, const char *, const char *);
s32 atexit(void (*)(void));
s32 func_00247384(void);

void func_00246E90(void)
{
    Functor tmp;
    Unk007725E0 *o;

    if (D_0072D420 == 0) {
        func_00505B90(&D_007725E0.a);
        func_00505B90(&D_007725E0.b);
        /* matching device: publish the guard before initializing the remaining fields. */
        *(volatile s8 *)&D_0072D420 = 1;
        D_007725E0.c = 0;
        /* The exit callback discards the cleanup result. */
        atexit((void (*)(void))func_00247384);
    }
    o = &D_007725E0;
    tmp.vt = D_006AEFD0;
    func_0036D8C8(&o->b, &tmp);
    func_00505BD4(&tmp);
    func_0036D7FC(&o->b);
    if (D_0072D428 == 0) {
        D_007725D0.vt = D_006AF000;
        D_007725D0.p = func_0036EDAC(0x24000, D_006EA788, D_006EA750);
        /* matching device: publish the guard before initializing the remaining fields. */
        *(volatile s8 *)&D_0072D428 = 1;
        D_007725D0.y = 0;
        D_007725D0.x = 0;
    }
    D_007725D0.x = D_007725D0.y;
}
