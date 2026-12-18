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

s32 func_0035B010(void *, Name);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
void func_00379128(void);
void func_0037913C(void);
void func_003794F8(s128, s128, f32);
void func_0037A598(s128, const char *, ...);
extern f32 D_00635488;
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

void func_003753C8(State *s)
{
    Name copy;
    s128 position;
    Entry *entry;

    if (!s->enabled)
        return;

    s->timer -= D_00635488;
    if (D_00699824) {
        func_00379128();
        position = s->position;
        if (s->timer < 0.2f)
            func_003794F8(position, red(1.0f, 0.0f), 10.0f);
        else
            func_003794F8(position, m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f), 10.0f);

        Name *name = &s->name;
        copy = s->name;
        entry = (Entry *)func_0035B010(D_00697D4C, copy);
        if (entry) {
            f64 distance = entry->minDistance;
            func_0037A598(position, D_007181B0, (const char *)name, (const char *)&s->tag,
                          distance, (f64)entry->maxDistance, entry->volumeCurve);
        }
        func_0037913C();
    }
    if (s->timer < 0.0f) {
        s32 play = 0;
        if (s->limit < 0 || s->count < s->limit)
            play = 1;
        if (play) {
            func_0036252C(&s->name, s->position, 0x40, 0x40, 0, 0, s->volume, 1.0f);
            ++s->count;
            s->timer += s->interval;
        }
    }
}
