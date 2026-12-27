#include "common.h"

struct Name {
    s128 a, b;
};
struct Sub_002CC1D0 {
    u8 pad0[0x30];
    u8 b30;
};
struct Obj_002CC1D0 {
    u8 pad0[0x180];
    Sub_002CC1D0 *p180;
    u8 pad184[0x18C - 0x184];
    s16 h18C;
    u8 pad18E[0x19C - 0x18E];
    f32 x19C;
    f32 y1A0;
    s32 m1A4;
};

extern const char D_006FBA10[];
extern "C" Name Octaword_fromText(const char *) throw();
extern "C" s32 sound_play(const Name &);
extern "C" void mgsPauseMenu_placeModel(Sub_002CC1D0 *, f32, f32);

/* Starts the pause menu with the hero's figure in its first pose as soon as the background picture is there. */
extern "C" void mgsPauseMenu_open(Obj_002CC1D0 *o)
{
    o->h18C = 0;
    o->p180->b30 = 1;
    o->x19C = 0.12f;
    o->y1A0 = -2.35f;
    o->m1A4 = 0;
    mgsPauseMenu_placeModel(o->p180, o->x19C, o->y1A0);
    sound_play(Octaword_fromText(D_006FBA10));
}
