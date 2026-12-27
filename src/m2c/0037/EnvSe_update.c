#include "common.h"
#include "m2c_ee_packed.h"

typedef struct { s128 a, b; } Name;
typedef struct {
    Name tag;
    Name name;
    s128 position;
    s32 limit;
    f32 interval, timer;
    s32 count;
    u8 enabled;
    u8 gap[7];
    u8 volume;
} State;
typedef struct {
    u8 pad[0x60];
    f32 maxDistance, minDistance;
    s32 volumeCurve;
} Entry;

s32 SoundEffectManager_findRow(void *, Name);
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
void debugDisplay_beginForced(void);
void debugDisplay_endForced(void);
void drawDebugSphere(s128, s128, f32);
void drawDebugTextAt(s128, const char *, ...);
extern f32 game_pictureTime;
extern void *D_00697D4C;
extern u8 D_00699824;
extern const char D_007181B0[];

/* matching device: make the low pair depend on the high pair to order the EE packs. */
static inline s128 red(f32 one, f32 zero)
{
    s128 zw = m2c_ee_ppacw_bits(one, zero);
    s128 xy;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(zero), "r"(one), "r"(zw));
    return m2c_ee_ppacw(zw, xy);
}

/* Counts down and plays the sound when its interval is over, up to its number of times; can show it as a coloured box
 * for debugging. */
void EnvSe_update(State *s)
{
    Name copy;
    s128 position;
    Entry *entry;

    if (!s->enabled)
        return;

    s->timer -= game_pictureTime;
    if (D_00699824) {
        debugDisplay_beginForced();
        position = s->position;
        if (s->timer < 0.2f)
            drawDebugSphere(position, red(1.0f, 0.0f), 10.0f);
        else
            drawDebugSphere(position, m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f), 10.0f);

        Name *name = &s->name;
        copy = s->name;
        entry = (Entry *)SoundEffectManager_findRow(D_00697D4C, copy);
        if (entry) {
            f64 distance = entry->minDistance;
            drawDebugTextAt(position, D_007181B0, (const char *)name, (const char *)&s->tag,
                          distance, (f64)entry->maxDistance, entry->volumeCurve);
        }
        debugDisplay_endForced();
    }
    if (s->timer < 0.0f) {
        s32 play = 0;
        if (s->limit < 0 || s->count < s->limit)
            play = 1;
        if (play) {
            sound_playAt(&s->name, s->position, 0x40, 0x40, 0, 0, s->volume, 1.0f);
            ++s->count;
            s->timer += s->interval;
        }
    }
}
