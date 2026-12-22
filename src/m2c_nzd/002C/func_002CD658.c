#include "common.h"

/* Draws a six-part meter and moves its needle in random steps towards a random target.
   Field names are inferred. */

typedef struct {
    s32 index, unk4, frame, unkC;
} Bar;

typedef struct {
    u8 pad0[0x1A4];
    Bar bars[6];
    u8 pad204[0x78];
    s32 group;
    u8 pad280[0x30];
    s16 value, target;
} Meter;

extern u8 D_00698E48[];
u32 func_0036F444(void *);
/* matching device: name the library function by label, so that it is called and not expanded in place. */
extern s32 Abs(s32) __asm__("abs");
void func_0038F028(s32, s32, f32);
void func_0038DA38(s32, s32, u32);

/* matching device: a macro, because the generator address is formed again at each use. */
#define RANDOM(n) Abs((func_0036F444(D_00698E48) >> 4) % (n))

void func_002CD658(Meter *self) {
    s32 remaining = 52 - self->value;
    s32 group = self->group;
    Bar *bar = self->bars;
    s32 i;

    for (i = 0; i < 6; i++, bar++) {
        s32 sizes[] = {2, 5, 8, 10, 12, 15};
        s32 used = 0;

        if (sizes[i] < remaining) {
            used = sizes[i];
            remaining -= sizes[i];
        } else if (remaining > 0) {
            used = remaining;
            remaining -= sizes[i];
        }
        if (used == 0) break;
        func_0038F028(group, bar->index, 15 - used);
        func_0038DA38(group, bar->index, 8);
    }
    if (self->value > self->target) {
        self->value -= RANDOM(6);
        if (self->value < self->target) self->target = RANDOM(53);
    } else if (self->value < self->target) {
        self->value += RANDOM(6);
        if (self->target < self->value) self->target = RANDOM(53);
    } else {
        self->target = RANDOM(53);
    }
}
