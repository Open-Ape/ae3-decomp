/* matching device: use -mno-check-zero-division for the unchecked group divisions. */
#include "common.h"

typedef struct { u128 first, second; } Name;
/* The table length and frame fields are inferred from the indexed calls and loads. */
typedef struct { void **slot[32]; f32 period, frame; } Display;

s32 func_00362178(const Name *);
void func_0038D9CC(void *, s32);
void func_0038DBF8(void *, f32, u8);
void func_0038DE20(void **, f32, f32, f32);
void func_0038F10C(void **, f32);
void func_0038F858(void **, f32, f32, f32);
extern const Name D_006F3C50;

void func_00537CAC(Display *display, f32 strength)
{
    /* matching device: keep the pre-increment frame in f1 during the wrap test. */
    register f32 old asm("$f1") = display->frame;
    f32 period = display->period;
    s32 i;
    f32 initial = 0.25f;
    /* matching device: retain the fade value through the frame test. */
    __asm__("" : "+f"(initial) : "f"(old), "f"(period));
    display->frame = old + 1.0f;
    if (old >= period)
        display->frame -= period;

    f32 frame = old;
    f32 fade = initial;
    /* matching device: retain the divisor in s2. */
    register s32 groups asm("s2") = 1;
    /* matching device: preserve runtime integer division. */
    __asm__("" : "+r"(groups));
    void ***slot = display->slot;
    i = 0;
    /* matching device: separate loop setup to preserve the order of the saved float moves. */
update_slots:
    for (; i < 16; i++, slot++) {
        func_0038D9CC(*slot, 8);
        func_0038F10C(*slot, frame);
        func_0038F858(*slot, frame, 1.0f, 1.0f);
        frame -= 1.0f;
        if (frame < 0.0f) {
            if (i == 4) {
                Name sound = D_006F3C50;
                func_00362178(&sound);
            }
            frame += 59.0f;
        }
        if (i % (16 / groups) == 0) {
            fade = 0.25f;
            func_0038DBF8(*slot, strength, 0);
            func_0038DE20(*slot, 1.0f, 1.0f, 1.0f);
        } else {
            func_0038DBF8(*slot, fade * strength, 0);
            func_0038DE20(*slot, 0.5f, 0.5f, 2.0f);
        }
        fade -= initial / (16 / groups);
    }
}
