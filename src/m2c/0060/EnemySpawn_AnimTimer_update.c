#include "common.h"
#include "m2c_macros.h"
void Timer_set(void *, f32);
typedef s32 (*Callback)(void *, void *);
extern f32 game_pictureTime;

/* Moves the animation of an enemy spawner on by one frame and reports when its countdown is over; can play it back or
 * hide the model at the end. */
s32 EnemySpawn_AnimTimer_update(void *arg0)
{
    u8 sp[0x10] __attribute__((aligned(16)));
    Callback **listener;
    f32 remaining;
    f32 limit;
    f32 timer;
    void *current;
    void *child;
    void *self;
    void *owner;
    void *next;
    s32 result = 0;
    owner = M2C_FIELD(arg0, void **, 0);
    self = arg0;
    if (owner != 0) {
        Timer_set(sp, (M2C_FIELD(owner, f32 *, 0x650)) + (M2C_FIELD(self, f32 *, 0xC)));
        next = M2C_FIELD(self, void **, 0);
        M2C_FIELD(owner, f32 *, 0x650) = M2C_FIELD(sp, f32 *, 0x0);
        if ((M2C_FIELD(next, f32 *, 0x650)) < 0.0f) {
            Timer_set(sp + 0x4, 0.0f);
            M2C_FIELD(next, f32 *, 0x650) = M2C_FIELD(sp, f32 *, 0x4);
        }
        owner = M2C_FIELD(self, void **, 0);
        limit = M2C_FIELD(self, f32 *, 4);
        if (limit <= (M2C_FIELD(owner, f32 *, 0x650))) {
            Timer_set(sp + 0x8, limit);
            int flag = M2C_FIELD(self, _Bool *, 0x11);
            M2C_FIELD(owner, f32 *, 0x650) = M2C_FIELD(sp, f32 *, 0x8);

            if (flag != 0) {
                current = M2C_FIELD(self, void **, 0);
                M2C_FIELD(current, s8 *, 0x880) = 1;
                child = M2C_FIELD(current, void **, 0x64C);
                if (child != 0) {
                    M2C_FIELD(child, s8 *, 0x30) = 0;
                }
            }
            if ((M2C_FIELD(self, u8 *, 0x10)) != 0) {
                M2C_FIELD(self, f32 *, 0xC) = (f32) (-(M2C_FIELD(self, f32 *, 0xC)));
            }
        }
        timer = M2C_FIELD(self, f32 *, 8);
        if (timer > 0.0f) {
            remaining = timer - game_pictureTime;
            M2C_FIELD(self, f32 *, 8) = remaining;
            if (remaining <= 0.0f) {
                M2C_FIELD(self, f32 *, 8) = 0.0f;
                listener = M2C_FIELD(self, Callback ***, 0x14);
                result = 1;
                if (listener != 0) {
                    /* matching device: keep the dispatch target in t7. */
                    register Callback callback asm("t7") = **listener;

                    callback(listener, self);
                    {
                        /* matching device: rebuild the result in v0 after dispatch. */
                        register s32 staged asm("v0") = 1;
                        /* matching device: preserve the return register through the join. */
                        __asm__("" : "+r"(staged));
                        result = staged;
                    }
                }
            } else {
                goto running;
            }
        } else {
            running:
            result = 0;
        }
    }
    return result;
}
