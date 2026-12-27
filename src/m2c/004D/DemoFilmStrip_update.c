#include "common.h"

s32 screen_isPictureDropped(void);
void DemoFilmStrip_draw(void *, s32);
extern f32 game_pictureTime;

/* matching device: use the EE max.s instruction for the lower clamp. */
static inline f32 EE_max(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }

/* matching device: use the EE min.s instruction for the upper clamp. */
static inline f32 EE_min(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }

typedef struct { f32 value; s32 state; f32 time; } Fade;

/* Fades the running film strips at the edges of the picture in or out within half a second and draws them; called
 * every frame. */
void DemoFilmStrip_update(Fade *p)
{
    f32 dt = game_pictureTime;
    p->time += dt;
    if (screen_isPictureDropped()) return;
    if (p->value > 0.0f) DemoFilmStrip_draw(p, (s32)(p->value * 127.0f));
    s32 mode = p->state;
    switch (mode) {
    case 0:
        p->value = EE_max(0.0f, p->value - 2.0f * game_pictureTime);
        break;
    case 1:
        p->value = EE_min(1.0f, p->value + 2.0f * game_pictureTime);
        break;
    }
}
