#include "common.h"
#include "m2c_ee_packed.h"

typedef m2c_ee_v4si Words;

/* Names are inferred: the shot starts with a header of six vectors before the data of the pool. */
struct Settings {
    s64 data[84] __attribute__((aligned(16)));
};
struct Name {
    Words lo, hi;
};
struct Shot {
    Name name;
    s128 position, velocity, scale, size;
    Settings settings;
};

/* matching device: like m2c_ee_vec4_bits, but packs the x and y lanes first. */
static inline s128 packLowFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Prepares the record for a new ball: empty name, no position and velocity, effect scales 1 and 3, and a copy of the
 * settings of the cannon. */
extern "C" void BulletEntity_CannonSettings_construct(Shot *self, const Settings *settings)
{
    self->settings = *settings;

    /* matching device: clearing the two halves around the vectors keeps two separate zeros. */
    Name empty;
    empty.lo = (Words)(s128)0;
    self->scale = packLowFirst(1.0f, 1.0f, 1.0f, 1.0f);
    self->size = packLowFirst(3.0f, 3.0f, 3.0f, 1.0f);
    empty.hi = (Words)(s128)0;
    self->name.lo = empty.lo;
    self->name.hi = empty.hi;
    self->position = self->velocity = packLowFirst(0.0f, 0.0f, 0.0f, 1.0f);
}
