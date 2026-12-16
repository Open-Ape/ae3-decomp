#include "common.h"

/* The pointer type is inferred from the word copy and its aliasing with the other fields. */
typedef struct {
    u32 m0;
    char *m4;
    s32 m8;
    s32 mC;
} Sub_0024285C;
typedef struct {
    u8 pad0[0x60];
    s32 m60;
    Sub_0024285C sub;
} Src_0024285C;
typedef struct {
    u32 m0;
    s32 m4;
    Sub_0024285C *m8;
    char *mC;
    void *m10;
    void *m14;
    s32 m18;
} Obj_0024285C;

extern u8 D_006490D0;
extern s32 func_003A8340(s32, u8);
extern void func_0024256C(void);

void func_0024285C(Obj_0024285C *o, Src_0024285C *s, s32 arg)
{
    o->m0 = s->m60;
    func_003A8340(o->m0, D_006490D0);
    o->m4 = s->sub.mC;
    o->m18 = arg;
    o->mC = s->sub.m4;
    o->m8 = &s->sub;
    o->m10 = func_0024256C;
    o->m14 = 0;
}
