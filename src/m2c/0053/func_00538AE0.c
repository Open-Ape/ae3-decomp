#include "common.h"

typedef struct UiGroup UiGroup;
typedef struct {
    UiGroup *group[7];
    s32 step, offset, frames;
    u8 active, forward;
    u8 pad[6];
    s32 state[7];
} Wheel;

/* matching device: retain the out-of-line call to abs. */
s32 int_abs(s32) asm("abs");
s32 sprintf(char *, const char *, ...);
void func_0038DA38(UiGroup *, s32, u32);
void func_0038DBF8(UiGroup *, f32, u8);
s32 func_0038E4BC(UiGroup *, const char *);
void func_0038EFC8(UiGroup *, f32);
extern s32 D_00649910;
extern s8 D_006B02A8[], D_006B02D0[];
extern const char *D_006B02B0[], *D_006B02D8[];
extern const char D_006F3E60[], D_006F3E68[];

void func_00538AE0(Wheel *self, f32 scale, f32 step)
{
    char name[16];
    s32 i, distance;
    /* matching device: keep the inner index in s3 across the label calls. */
    register s32 j asm("s3");
    f32 pos;

    for (i = 0; i < 7; i++) {
        pos = (f32)i * 8.999999f + (f32)self->offset;
        if (pos >= 63.0f) {
            pos -= 63.0f;
        }
        if (self->state[i] == 2) {
            if (D_00649910 == 0) {
                for (j = 0; j < D_006B02A8[i]; j++) {
                    sprintf(name, D_006F3E60, D_006B02B0[i], j);
                    func_0038DA38(self->group[i], func_0038E4BC(self->group[i], name), 8);
                }
            } else {
                for (j = 0; j < D_006B02D0[i]; j++) {
                    sprintf(name, D_006F3E60, D_006B02D8[i], j);
                    func_0038DA38(self->group[i], func_0038E4BC(self->group[i], name), 8);
                }
            }
        } else {
            func_0038DA38(self->group[i], func_0038E4BC(self->group[i], D_006F3E68), 8);
        }
        func_0038EFC8(self->group[i], pos * step);
        distance = (s32)pos;
        if (pos > 31.0f) {
            distance = int_abs((s32)(pos - 63.0f));
        }
        if (distance < 6) {
            func_0038DBF8(self->group[i], (f32)(30 - distance) * scale * 0.026666665f + 0.2f, 0);
        } else {
            func_0038DBF8(self->group[i], (f32)(30 - distance) * scale * 0.013333333f + 0.2f, 0);
        }
    }

    if (self->state[0] != 2 && self->state[1] != 2 && self->state[2] != 2 &&
        self->state[3] != 2 && self->state[4] != 2 && self->state[5] != 2 &&
        self->state[6] != 2) {
        self->active = 0;
    }
    if (self->active) {
        if (self->forward) {
            self->offset += self->step;
            if (self->offset >= 63) {
                self->offset -= 63;
            }
        } else {
            self->offset -= self->step;
            if (self->offset <= 0) {
                self->offset += 63;
            }
        }
        if (--self->frames <= 0) {
            self->active = 0;
        }
    }
}
