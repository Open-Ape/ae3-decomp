#include "common.h"

typedef struct {
    u8 b0;
    s32 mode;
} Self;

s32 func_00126F94(Self *);
s32 func_0038AA78(void *, s32);
void *func_0015C1E8(void);
s32 func_0015C180(void *);
void func_0015C0F0(void *);
void func_0012673C(Self *, s32);
extern char D_00699D38[];

void func_00126D90(Self *self)
{
    char *pad;
    s32 four;
    s32 r;
    if (func_00126F94(self))
        return;
    if (!self->b0)
        return;
    pad = D_00699D38;
    four = 4;
    r = func_0038AA78(pad, 0);
    if (r == 5) {
        switch (self->mode) {
        case 0:
            switch (func_0015C180(func_0015C1E8())) {
            case 4:
                func_0012673C(self, 2);
                break;
            case 2:
                func_0012673C(self, 1);
                break;
            case 5:
                func_0015C0F0(func_0015C1E8());
                self->b0 = 0;
                break;
            }
            break;
        case 1:
            if (func_0015C180(func_0015C1E8()) == four)
                func_0012673C(self, 0);
            break;
        case 2:
            if (func_0015C180(func_0015C1E8()) == 30)
                func_0012673C(self, 0);
            break;
        }
    } else if (func_0038AA78(pad, 0) == 6) {
        switch (self->mode) {
        case 0:
            self->b0 = 0;
            break;
        case 1:
        case 2:
            func_0012673C(self, 1);
            break;
        }
    }
}
