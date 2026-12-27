/* A part of cowboy.cpp that only matches with -fno-gcse. */
#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/cowboy.h"

/* Blue as long as nothing is marked. With enemies in the list it goes to one of them and is red: to one that was marked less than
 * 0.2 seconds ago, probably, else to the best one. */
void CowboyPowerShoot::drawLaser()
{
    if (laser) {
        u128 to = laserTo;
        Target *chosen = 0;
        u32 color = 0xFFFF3000;
        AimList *list = &targets;
        s32 count = targets.count;
        if (count > 0) {
            s32 i = 0;
            do {
                Target *target = list->items[i++];
                f32 time = *(f32 *)&target->kind;
                if (time > 0.0f && time < 0.2f) {
                    chosen = target;
                    break;
                }
            } while (i < count);
            if (!chosen) {
                chosen = AimList_choose(&targets, 0);
            }
        }
        if (chosen) {
            to = chosen->aimPoint;
            color = 0xFF5020FF;
        }
        laserSightApi_setEndsAndColors(laser, laserFrom, to, color, 0x80FF2010);
        laserSightApi_draw(laser);
    }
}
