/* Belongs to damage.cpp. Alone because of its build.flags: -fforce-addr -fno-strict-aliasing keep the order of loads and stores. */
#include "game/player/player.h"
#include "game/player/damage.h"

extern "C" s32 StruggleCounter_update(s32 *counter);     /* adds the changes of both sticks in this frame and half a one for the time, returns the changes */

/* matching device: the smaller of two numbers is one instruction of the EE. */
static inline f32 lesser(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline s32 isBelow(PlayerHolding *self, f32 passed, s32 most) { return self->shakes + (s32)passed < most; }

/* The more he shakes the sticks the faster is the motion: 1 to 3 times. */
PlayerState *PlayerHolding::struggle()
{
    /* matching device: the next state is in t6 on both ways. */
    register PlayerState *next asm("t6");
    s32 free = false;
    PlayerBody *body = this->body;
    /* matching device: his body is looked up before the speed is cleared. */
    asm("" : "+r"(body));
    s32 most = needed;
    *(s32 *)&body->mover.velocity.flat.duration = 0;
    body->mover.velocity.flat.value = 0;
    *(s32 *)&body->mover.velocity.flat.time = 0;
    body->mover.velocity.flat.end = 0;
    body->mover.velocity.flat.start = 0;
    if (most != 0)
        free = isBelow(this, passed, most) == 0;
    if (free & 0xFF) {
        next = PlayerStand_create(body, 6);
        asm volatile("" : : "r"(next));
    } else {
        f32 now = (f32)StruggleCounter_update(&needed);
        f32 slower = speed * 0.9f;
        speed = slower;
        speed = lesser(slower + now * 0.5f, 2.0f);
        ModelMotion *motion = PlayerBody_getMotion(body);
        next = 0;
        motion->layers->current->speed = speed + 1.0f;
    }
    return next;
}
