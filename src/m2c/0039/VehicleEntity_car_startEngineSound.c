#include "common.h"

typedef struct { u128 a, b; } Name;
extern const Name D_0071E600;
s32 sound_play(const Name *);
void sound_setVolume(s32, s32);
void VehicleSound_play(void *);

/* Plays the ignition and starts the running engine sound; called when the player gets into the car. */
void VehicleEntity_car_startEngineSound(u8 *self)
{
    Name copy;
    u128 a = D_0071E600.a;
    u128 b = D_0071E600.b;
    /* matching device: keep the first lane live across the receiver copy. */
    asm("" : "+r"(self) : "r"(a));
    /* matching device: form the member address between the second load and the stack copy. */
    asm("addiu %0,%0,0xD30" : "+r"(self) : "r"(b) : "memory");
    copy.a = a;
    copy.b = b;
    s32 id = sound_play(&copy);
    s32 limit = 0x7F;
    /* matching device: put the limit in the call delay slot. */
    asm("" : "+r"(limit));
    sound_setVolume(id, limit);
    VehicleSound_play(self);
}
