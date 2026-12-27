/* matching device: -fno-optimize-sibling-calls preserves the retail instruction order. */
#include "common.h"

typedef struct {
    u8 pad0[0x150];
    struct { s32 a, b; } f150;
    u8 pad158[4];
    void *f15C;
    s32 f160;
    u8 pad164[0x60];
    s32 count;
    u8 pad1C8[0x2C];
    u8 flag;
    u8 pad1F5[0x197];
    f32 timer;
} Stone;

extern f32 game_pictureTime;
typedef struct { u8 empty; } Fn;
Fn EntityModels_update(s32, s32, s32);
Fn TrackList_update(void *, s32, s32);
void Stone_updateBetweenPlaces(Stone *);
void Stone_updateOnPath(Stone *);

void Stone_update(Stone *p)
{
    Stone *base = p;

    p->timer += game_pictureTime;
    p->count++;
    {
        Stone *bounds = base;
        __typeof__(bounds->f150.b) arg = bounds->f150.b;
        /* matching device: keep the second iterator live before loading the first. */
        __asm__("" : "+r"(arg));
        EntityModels_update(bounds->f150.a, arg, 0);
    }
    TrackList_update(p->f15C, p->f160, 0);
    if (p->flag)
        Stone_updateBetweenPlaces(p);
    else
        Stone_updateOnPath(p);
}
