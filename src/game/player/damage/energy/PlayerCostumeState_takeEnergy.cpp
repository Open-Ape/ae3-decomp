/* Belongs to damage.cpp. Alone because of its build.flags: with -fno-cse-skip-blocks the number 20 is loaded again after the branch. */
#include "game/player/player.h"
#include "game/player/damage.h"

extern "C" {
void screen_flashRed();                                   /* the picture gets red for a moment, probably */
PlayerState *Undress_create(PlayerBody *body);           /* "Undress" */
struct PlayerStatus;
extern PlayerStatus playerStatus;
extern f32 D_00649918;                                  /* his energy */
f32 PlayerStatus_addEnergy(PlayerStatus *status, f32 change);    /* changes it and returns it */
void *statusValues_get();                                  /* the status display */
void StatusValues_setEnergy(void *display, f32 energy);
}

/* matching device: the smaller of two numbers is one instruction of the EE. */
static inline f32 lesser(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Whole numbers only. matching device: both conversions stay in the floating-point unit. */
static inline f32 truncated(f32 x)
{
    asm("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(x));
    return x;
}

/*
 * Takes energy: at most 20, and only down to the next multiple of 20, so that each hit costs one biscuit. Nothing in a stage without
 * damage (stageFlags 0x10). If nothing is left: "Undress" with a costume, "Die" without; otherwise 0.
 */
extern "C" PlayerState *PlayerCostumeState_takeEnergy(PlayerState *self, f32 power)
{
    if (!(power <= 0.0f)) {
        PlayerBody *body = self->body;
        f32 energy = 20.0f;
        energy = lesser(power, energy);
        PlayerBody_setUntouchable(body, 0.0f);
        screen_flashRed();
        f32 change = -energy;
        if (!(body->stageFlags & 0x10))
            change = 0.0f;
        energy = D_00649918;
        if (change != 0.0f) {
            f32 above = energy - truncated(energy / 20.0f) * 20.0f;
            if (above > 0.0f)
                change = -above;
        }
        energy = PlayerStatus_addEnergy(&playerStatus, change);
        StatusValues_setEnergy(statusValues_get(), energy);
        if (energy <= 0.0f) {
            if (player_getCostume())
                return Undress_create(body);
            return PlayerDieNoEnergy_create(body);
        }
        return 0;
    }
    return 0;
}
