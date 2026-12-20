#include "common.h"

/* Field roles inferred from the step counter and handle calls. */
typedef struct {
    s32 x0;
    s32 handle;
} Sub0051EDF0;

typedef struct {
    s32 step;
    Sub0051EDF0 sub;
} Fade0051EDF0;

typedef struct {
    u8 pad[0x28];
    void *screen;
} Globals0051EDF0;

extern s8 D_0072C7A0;
extern u8 D_00771798[];
extern Globals0051EDF0 *D_00649434;
void func_0051EA20(Sub0051EDF0 *, u8);
void func_0051EBE4(Sub0051EDF0 *);
void func_0049A688(void *);
_Bool func_001DB164(void *, u32 *, s32);
_Bool func_001DA880(void *, s32, u8, s32);
u8 func_001DB6A4(void *, s32, s32 *);
_Bool func_001DB798(void *, s32);
void func_00284140(s64, s64);
u32 func_003B7820(void *);
u64 *func_00283F54(void *);
s32 func_003B7840(void *, s32);

/* matching device: -fforce-addr orders the argument setup for the handle calls. */
s32 func_0051EDF0(Fade0051EDF0 *f) {
    s32 n;
    u32 id;
    s32 extra;
    void *screen;

    if (f->step > 0) {
        if (f->step == 1) {
            func_0051EA20(&f->sub, 1);
        }
        func_0051EBE4(&f->sub);
    }
    f->step++;
    if (f->step == 17) {
        Sub0051EDF0 *sub = &f->sub;
        u8 *res;

        if (!D_0072C7A0) {
            func_0049A688(D_00771798);
            D_0072C7A0 = 1;
        }
        res = D_00771798;
        if (func_001DB164(res, &id, f->sub.handle) && func_001DA880(res, id, 1, 0)) {
            func_001DB6A4(res, id, &extra);
        }
        func_001DB798(res, id);
        sub->handle = -1;
        func_00284140(0, 0);
        f->step = -1;
        return 0;
    }

    n = f->step - 1;
    func_00284140((n & 3) * 4 - 6, (n >> 2) * 4 - 6);
    screen = D_00649434->screen;
    /* matching device: keep the returned packet end in v0 until the call delay slot. */
    register u64 *end asm("v0") = func_00283F54((void *)func_003B7820(screen));
    asm("" : "+r"(end));
    func_003B7840(screen, (s32)end);
    return 1;
}
