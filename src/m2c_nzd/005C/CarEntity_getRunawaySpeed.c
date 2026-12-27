#include "common.h"
#include "game/entity/CarEntity.h"

/* Tells whether the player is on the same or a neighbouring section, and gives the speed for fleeing: forward, or
 * backward if the player is ahead. */
s32 CarEntity_getRunawaySpeed(CarEntity *o, f32 *out) {
    u32 n = o->linksEnd - o->links;
    u32 index = (u32)o->link;
    u32 target = (u32)o->f2E8;
    u32 prev = (index - 1) % n;
    u32 next = (index + 1) % n;
    if (target == index || target == prev || target == next) {
        if (target == prev || target == index) {
            *out = o->settings.runawaySpeed;
        } else {
            *out = -o->settings.runawaySpeed;
        }
        return 1;
    }
    return 0;
}
