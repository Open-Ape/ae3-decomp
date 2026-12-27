#include "common.h"
#include "m2c_macros.h"

typedef struct {
    u8 pad[0x40];
    s128 position;
    s32 mode;
    f32 start, time;
    u8 pad5C[8];
    f32 range;
    u8 active;
} Object;
extern void *stagePlaceholders;
extern u8 gameRandom[];
extern f32 D_00699828;
s32 PlaceholderTable_find(void *, void *);
f32 Random_float(void *, f32, f32);

/* Puts a sound of the surroundings at its placeholder in the stage and sets the time until it plays first: interval
 * plus a random part, in seconds. */
void EnvSe_placeAndStart(Object *p)
{
    f32 dt;
    void *src = (void *)PlaceholderTable_find(stagePlaceholders, p);
    p->position = M2C_FIELD(src, s128 *, 0x20);
    f32 range = p->range;
    p->time = p->start;
    dt = Random_float(gameRandom, 0, range);
    p->time += dt + D_00699828;
    if (p->mode == 1)
        p->active = 1;
}
