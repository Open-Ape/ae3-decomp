/* Apply an immediate fade to all three channels, or store the speed for a timed fade. */
#include "common.h"

typedef struct Fade {
    u8 pad0[0x30];
    void *t30;
    u8 pad34[4];
    void *t38;
    u8 pad3c[4];
    void *t40;
    u8 pad44[8];
    f32 cur;
    f32 target;
    f32 speed;
    u8 pad58[4];
    f32 scale;
} Fade;

extern Fade *D_006477E8;
extern f32 game_pictureTime;
void bgm_setVolume(void *, f32);

static inline f32 Fabs(f32 x)
{
    /* matching device: take the absolute value in the source register. */
    __asm__("abs.s %0,%0" : "+f"(x));
    return x;
}

static inline f32 scaled(f32 change, f32 scale)
{
    return change * scale;
}

void music_fadeTo(f32 target, f32 time)
{
    if (time != 0.0f) {
        Fade *g = D_006477E8;
        f32 k = game_pictureTime;
        f32 d = Fabs(target - g->cur) / time;
        g->target = target;
        /* matching device: preserve operand order at the common multiply. */
        if (target != 0.0f)
            k = scaled(d, k);
        else
            k = scaled(d, k);
        g->speed = k;
    } else {
        Fade *g = D_006477E8;
        f32 v;
        g->target = target;
        v = target * g->scale;
        g->cur = target;
        bgm_setVolume(g->t30, v);
        bgm_setVolume(g->t38, v);
        bgm_setVolume(g->t40, v);
    }
}
