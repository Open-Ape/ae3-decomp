#include "common.h"

/* The saved name spans two quadwords and the rates are stored at 0xA7C. */
struct Name {
    s128 x, y;
    Name() {}
    Name(const Name &n) { x = n.x; y = n.y; }
};
struct Entry { u8 pad[0x10]; Name name; };
struct VehicleEntity_tank {
    u8 pad[0xA40];
    Name saved;
    u8 gap[4];
    s32 a64, a68;
    u8 reserved[12];
    s32 a78;
    f32 rate;
};

extern "C" {
extern f32 game_pictureTime;
extern Name D_0071FAC0;
extern const char D_0071FAE0[], D_0071FAF8[];
Entry *cameras_getCurrent();
void cameras_changeByName(const Name &, s32, f32);
Name Octaword_fromText(const char *);
void sound_play(const Name &);

void VehicleEntity_tank_onInsideView(VehicleEntity_tank *p, u8 enable)
{
    if (enable) {
        p->saved = cameras_getCurrent()->name;
        cameras_changeByName(Name(D_0071FAC0), 0, game_pictureTime * 10.0f);
        p->a78 = 0;
        p->rate = 0.07f;
        sound_play(Octaword_fromText(D_0071FAE0));
    } else {
        cameras_changeByName(p->saved, 0, game_pictureTime * 10.0f);
        p->rate = -0.07f;
        sound_play(Octaword_fromText(D_0071FAF8));
    }
    p->a68 = p->a64 = 0;
}
}
