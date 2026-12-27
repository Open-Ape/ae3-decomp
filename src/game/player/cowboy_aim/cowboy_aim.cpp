/* A part of cowboy.cpp that only matches with -fno-schedule-insns. */
#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/cowboy.h"

/* The same as SearchCone. matching device: with the types that the compiler can store after the call. */
struct ConeWords {
    Vector tip;
    s128 direction;
    s32 kinds;
    f32 range, angle, height;
};

/* Looks for up to `wanted` enemies in a cone of 18 degrees to each side of the aim. height: how far they may be above or below, 0: as
 * the cone is; clear: the list is emptied first. */
void CowboyCostume::findTargets(AimList *list, s32 kinds, s32 wanted, u8 clear, f32 height, f32 range)
{
    /* matching device: save the number in s3 across the call. */
    register s32 most asm("s3") = wanted;
    ConeWords cone;
    f32 above = aimHeight;
    PlayerBody *player = this->player;
    /* matching device: keep the number live beside the load of the player. */
    asm("" : "+r"(most));
    s128 axis = (s128)direction;
    /* matching device: the height is put into the place as signed integers, see putHeight. */
    s128 place = putHeight((s128)player->mover.position.flat.value, player->mover.position.height.value);
    s128 up = (s128)simd_Vector_make(0.0f, above, 0.0f, 0.0f);
    cone.direction = axis;
    cone.tip = add((Vector)place, (Vector)up);
    cone.kinds = kinds;
    cone.range = range;
    cone.angle = 0.3141592145f;
    cone.height = height;
    AimList_findTargets(list, (const SearchCone *)&cone, most, clear);
}
