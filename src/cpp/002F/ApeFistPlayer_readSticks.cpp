#include "common.h"

struct Pad {
    u8 pad0[0x238];
    s32 side;
    u8 pad23C[0x2D38 - 0x23C];
    f32 trigger[4];
    bool changed[2];
    s32 held[4];
    f32 peak[4];
};
struct SideInput { f32 pad[2]; f32 x0, y0, x1, y1; };

extern SideInput pads_states[];
extern const f32 D_007028C8;
extern const f32 D_007028CC;

/* matching device: the absolute value is one hand-written instruction. */
static inline f32 Abs(f32 value)
{
    f32 result;
    __asm__("abs.s %0, %1" : "=f"(result) : "f"(value));
    return result;
}

/* Turns the two analog sticks into single pushes and releases, one per axis. */
extern "C" void ApeFistPlayer_readSticks(Pad *self)
{
    SideInput *input = &pads_states[self->side];
    f32 value[4] = { input->x0, input->y0, input->x1, input->y1 };
    f32 limit[4];

    for (s32 i = 0; i < 2; i++) {
        /* matching device: only the second absolute value is hand-written; it keeps the flag out of the delay slot. */
        bool wide = __builtin_fabsf(value[i * 2]) >= Abs(value[i * 2 + 1]);
        limit[i * 2] = wide ? D_007028C8 : D_007028CC;
        limit[i * 2 + 1] = !wide ? D_007028C8 : D_007028CC;
    }
    for (s32 i = 0; i < 2; i++) {
        self->changed[i] = 0;
        for (s32 j = 0; j < 2; j++) {
            s32 k = i * 2 + j;
            f32 delta = value[k] - self->peak[k];
            if (self->peak[k] >= 0.0f && value[k] > 0.0f) {
                if (self->held[k] == 0) {
                    if (value[k] > limit[k] && delta > 0.1f) {
                        self->trigger[k] = 1.0f;
                        self->peak[k] = value[k];
                        self->held[k] = 1;
                        self->changed[i] = 1;
                    } else if (delta < 0.0f) {
                        self->peak[k] = value[k];
                    }
                } else if (self->held[k] == 1) {
                    if (value[k] < limit[k] || delta < -0.1f) {
                        self->trigger[k] = 0.0f;
                        self->peak[k] = value[k];
                        self->held[k] = 0;
                        self->changed[i] = 1;
                    } else if (delta > 0.0f) {
                        self->peak[k] = value[k];
                    }
                }
            } else if (self->peak[k] <= 0.0f && value[k] < 0.0f) {
                if (self->held[k] == 0) {
                    if (value[k] < -limit[k] && delta < -0.1f) {
                        self->trigger[k] = -1.0f;
                        self->peak[k] = value[k];
                        self->held[k] = 1;
                        self->changed[i] = 1;
                    } else if (delta > 0.0f) {
                        self->peak[k] = value[k];
                    }
                } else if (self->held[k] == 1) {
                    if (value[k] > -limit[k] || delta > 0.1f) {
                        self->trigger[k] = 0.0f;
                        self->peak[k] = value[k];
                        self->held[k] = 0;
                        self->changed[i] = 1;
                    } else if (delta < 0.0f) {
                        self->peak[k] = value[k];
                    }
                }
            } else {
                self->trigger[k] = 0.0f;
                self->peak[k] = 0.0f;
                self->held[k] = 0;
            }
        }
    }
}
