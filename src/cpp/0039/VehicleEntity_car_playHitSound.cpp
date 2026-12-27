#include "common.h"

struct Name {
    s128 a, b;
};

extern "C" {
extern const Name D_0071E620;
extern const Name D_0071E640;
extern const Name D_0071E660;
s32 sound_play(const Name &);
}

/* Plays the sound of a hit against a wall or of a landing: 0 scrape, 1 crash, 2 damage; returns the sound. */
extern "C" s32 VehicleEntity_car_playHitSound(void *self, s32 kind)
{
    switch (kind) {
    case 1:
        return sound_play(Name(D_0071E620));
    case 2:
        return sound_play(Name(D_0071E640));
    default:
        return sound_play(Name(D_0071E660));
    }
}
