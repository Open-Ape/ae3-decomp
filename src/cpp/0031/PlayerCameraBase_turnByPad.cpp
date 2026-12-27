#include "common.h"

typedef struct { s128 lo, hi; } Name;

/* How far one frame of input may turn the view, and the limits of the vertical angle. */
struct Range { u8 stick; f32 turn, tilt, low, high; };

/* Field names below are inferred from how this function uses them. */
struct Input {
    u32 held;
    s32 pad;
    f32 x, y;
};

struct Camera {
    u8 pad000[0x220];
    f32 yaw[7];
    f32 pitch[7];
    u8 pad258[0x298 - 0x258];
    f32 zoom;
    u8 pad29C[0x408 - 0x29C];
    f32 heldTime;
    f32 boost;
};

extern "C" {
extern f32 game_pictureTime;
extern Input pads_states;
extern f32 D_006E0328;
extern const Name D_00709340;
void *getGameValues(void);
f32 AngleTween_turn(f32 *, f32, f32, f32);
s32 Variables_getNumber(void *, Name *);

static inline f32 Abs(f32 v)
{
    f32 result;
    /* matching device: the bound is loaded ahead of the absolute value. */
    asm("abs.s %0,%1" : "=f"(result) : "f"(v));
    return result;
}

static inline f32 Min(f32 a, f32 b) { return a <? b; }

static inline f32 AxisX(const Input *input, const Range *range)
{
    if (input->held & 0x20)
        return 1.0f;
    if (range->stick)
        return input->x;
    return 0.0f;
}

static inline f32 AxisY(const Input *input, const Range *range)
{
    if (input->held & 4)
        return 1.0f;
    if (input->held & 8)
        return -1.0f;
    if (range->stick)
        return -input->y;
    return 0.0f;
}

/* Turns the camera from the held buttons and the stick. Turning at full speed for 0.3 s adds a speed boost. */
s32 PlayerCameraBase_turnByPad(Camera *self, Range *range)
{
    s32 moved = 0;
    f32 scale = 1.0f - self->zoom / (D_006E0328 - 20.0f) * -0.5f;
    scale *= self->boost + 1.0f;

    const Input *input = &pads_states;
    f32 x;
    if (input->held & 0x10)
        x = -1.0f;
    else
        x = AxisX(input, range);
    if (x != 0.0f) {
        AngleTween_turn(self->yaw, range->turn * x * scale, -3.1415927f, 3.1415927f);
        moved = 1;
    }

    f32 y = AxisY(input, range);
    void *options = getGameValues();
    Name name = D_00709340;
    if ((u8)Variables_getNumber(options, &name))
        y = -y;
    if (y != 0.0f) {
        AngleTween_turn(self->pitch, range->tilt * y * scale, range->low, range->high);
        moved = 1;
    }

    if (moved && (Abs(x) >= 1.0f || Abs(y) >= 1.0f)) {
        self->heldTime += game_pictureTime;
        if (self->heldTime >= 0.3f) {
            f32 t = self->heldTime - 0.3f;
            t += t;
            self->boost = Min(t * t, 1.15f);
        }
    } else {
        self->heldTime = 0.0f;
        self->boost = 0.0f;
    }
    return moved;
}
}
