#include "game/scripts/mot_stream.h"

using simd::Octaword;

/* matching device: a field as a plain variable; the compiler orders loads and stores of those differently. */
#define PLAIN(type, field) (*(type *)(u8 *)&(field))

extern "C" {

void PoseKeys_construct(PoseKeys *keys, const u8 *allocator);
void IntTrack_constructMalloc(IntTrack *track, const u8 *allocator);

/* The constructor for a complete object; DemoActor_construct_base is the other one. */
void DemoActor_construct(DemoActor *self, const Octaword *name, const Octaword *modelName, const Octaword *placeName,
                         s32 number)
{
    u8 listAllocator[16] __attribute__((aligned(16)));
    s8 vectorAllocator;

    vectorAllocator = 0;
    PLAIN(s32, self->number) = number;
    PLAIN(u128, self->name.lo) = PLAIN(const u128, name->lo);
    PLAIN(s32, self->weapon) = 0;
    PLAIN(s32, self->hat) = 0;
    PLAIN(u128, self->name.hi) = PLAIN(const u128, name->hi);
    PLAIN(s32, self->length) = 0;
    PLAIN(s32, self->nodes.first) = 0;
    PLAIN(u128, self->modelName.lo) = PLAIN(const u128, modelName->lo);
    PLAIN(s32, self->nodes.last) = 0;
    PLAIN(s32, self->nodes.limit) = 0;
    PLAIN(u128, self->modelName.hi) = PLAIN(const u128, modelName->hi);
    PLAIN(u128, self->place.name.lo) = PLAIN(const u128, placeName->lo);
    PLAIN(u128, self->place.name.hi) = PLAIN(const u128, placeName->hi);
    PoseKeys_construct(&self->place.keys, (u8 *)&vectorAllocator);
    IntTrack_constructMalloc(&self->visibility, listAllocator);
    self->hasLamp = false;
    self->hasEnergyLine = false;
    self->lampIsOn = false;
    self->effect.index = -1;
    self->effect.serial = -1;
    self->isPink = false;
    self->isBlue = false;
    self->isYellow = false;
    self->isRed = false;
    self->isSpecter = false;
    self->isPlayer = false;
    self->isNpc = false;
    self->isSoldier = false;
    self->shadowHeight = 0;
}

}
