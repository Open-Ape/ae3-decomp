#include "common.h"

/* Layout inferred from the packed stick lanes and the two timers. */
struct Pilot {
    void *owner;
    bool alternate;
    u8 pad5[0xB];
    bool active;
    u8 pad11[0xF];
    s128 sticks;
    u8 pad30[0x10];
    f32 time, limit;
};

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

extern "C" {
void *RobotDisplay_get(s32);
void RobotDisplay_setColor(void *, f32, f32, f32);
void RobotDisplay_showLeftArrow(void *);
void RobotDisplay_showRightArrow(void *);
void RobotDisplay_showTarget(void *, f32, f32, f32);
void RobotDisplay_showDistance(void *, f32, f32, f32);
}

/* matching device: read the low word of a packed vector as a scalar. */
static inline f32 low(s128 v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getX(s128 v) { return low(v); }
static inline f32 getY(s128 v) { return low((s128)__builtin_mips5900_prot3w((v4si)v)); }
static inline f32 getW(s128 v)
{
    return low((s128)__builtin_mips5900_prot3w((v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0)));
}

/* Shows the mark and the distance of the target, or an arrow to the side where it is. */
extern "C" void RobotHud_showTarget(Pilot *self)
{
    s128 sticks = self->sticks;
    f32 x = getX(sticks);
    f32 y = getY(sticks);
    f32 w = getW(sticks);

    s32 active = self->active;
    if (!active) {
        RobotDisplay_setColor(RobotDisplay_get(0), 1.0f, 1.0f, 0.0f);
        return;
    }
    if (self->time < self->limit) {
        if ((w > 0.0f && x < -1.0f) || (w < 0.0f && x > 0.0f)) {
            RobotDisplay_showLeftArrow(RobotDisplay_get(0));
            return;
        }
        if ((w > 0.0f && x > 1.0f) || (w < 0.0f && x < 0.0f)) {
            RobotDisplay_showRightArrow(RobotDisplay_get(0));
            return;
        }
    }
    if (w < 0.0f)
        return;
    /* matching device: the second test narrows the flag to a byte again. */
    asm("" : "+r"(active));
    if ((u8)active) {
        if (self->alternate)
            RobotDisplay_setColor(RobotDisplay_get(0), 1.0f, 0.2f, 0.2f);
        else
            RobotDisplay_setColor(RobotDisplay_get(0), 1.0f, 1.0f, 0.0f);
        if (x > -1.5f && x < 2.5f && y > -1.5f && y < 2.5f) {
            RobotDisplay_showTarget(RobotDisplay_get(0), 0.0f, x * 0.5f, y * 0.5f);
            RobotDisplay_showDistance(RobotDisplay_get(0), self->time, x * 0.5f, y * 0.5f);
        }
        self->active = false;
    }
}
