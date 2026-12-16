#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad00[0x140];
    s32 count;
    s32 pages[10];
    u8 pad16C[0];
    s32 cur;
    u8 dir;
    u8 pad171[3];
    s32 state;
    u8 pad178[4];
    u8 sub;
} Controller;

typedef struct {
    s32 f0;
    s32 f4;
} Sys;

s32 func_00126F94(void *);
void func_0012673C(void *, s32);
void func_00153804(Controller *);
void func_00153FA0(Controller *);
void func_00154F30(Controller *);
void func_001559EC(Controller *);
void func_0015678C(Controller *);
void func_00157078(Controller *);
void func_001578E0(Controller *);
void func_001580D0(Controller *);
void func_00158864(Controller *);
s32 func_00159028(Controller *);
s32 func_00152250(Controller *, s32);
s32 func_00362178(Key *);
void *func_0038AA78(void *, s32);
extern Key D_006CBE20;
extern Key D_006CBE40;
extern char D_00699D38[];
/* matching device: keep the controller pointer reloads conditional. */
extern __attribute__((weak)) u8 *D_006A5AB4;
/* matching device: preserve the separate input samples. */
extern volatile Sys D_006496F8;

static inline s32 PadDown(volatile Sys *p, s32 mask)
{
    return p->f4 & mask;
}

s32 func_00152F58(Controller *self)
{
    Key key;
    if (func_00126F94(D_006A5AB4) == 0) {
        if (D_006496F8.f4 & 2) {
            func_0012673C(D_006A5AB4, 0);
            return 0;
        }
        else if (*D_006A5AB4 != 0)
            return 0;
    }
    if (self->sub != 0) {
        u8 *e = (u8 *)self + self->cur * 4;
        switch (*(s32 *)(e + 0x144)) {
        case 2:
            func_00154F30(self);
            break;
        case 4:
            func_0015678C(self);
            break;
        case 0:
        case 1:
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
        }
    } else {
        s32 r = 0;
        char *pad;
        u8 *e = (u8 *)self + self->cur * 4;
        switch (*(s32 *)(e + 0x144)) {
        case 0:
            func_00153804(self);
            break;
        case 1:
            func_00153FA0(self);
            break;
        case 2:
            func_00154F30(self);
            break;
        case 3:
            func_001559EC(self);
            break;
        case 4:
            func_0015678C(self);
            break;
        case 5:
            func_00157078(self);
            break;
        case 6:
            func_001578E0(self);
            break;
        case 7:
            func_001580D0(self);
            break;
        case 8:
            func_00158864(self);
            break;
        case 9:
            r = func_00159028(self);
            break;
        }
        if (r != 0)
            return self->state;
        pad = D_00699D38;
        if ((s32)func_0038AA78(pad, 0) == 5)
            return self->state;
        if ((s32)func_0038AA78(pad, 0) == 6)
            return self->state;
        if (func_00152250(self, 2) != 0) {
            if (self->cur != 0) {
                key = D_006CBE20;
                func_00362178(&key);
                self->dir = 0;
                self->cur--;
            }
        } else if (func_00152250(self, 3) != 0) {
            if (self->count - 1 != self->cur) {
                key = D_006CBE40;
                func_00362178(&key);
                self->dir = 1;
                self->cur++;
            }
        }
    }
    return self->state;
}
