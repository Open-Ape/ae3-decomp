#include "common.h"
#include "m2c_macros.h"
/* Name constructor with explicit destination storage. */
void Octaword_fromText(void *, const void *);
extern M2C_UNK D_006E32C0;

/* Start values for the settings of a stream that pushes: water, 10 units wide and high, step of one second. */
void ForceEntitySettings_construct(void *arg0) {
    struct { u128 lo; u128 hi; } key;

    key.lo = 0;
    key.hi = 0;
    /* matching device: keep the first quadword clear before the constructor call. */
    M2C_FIELD(arg0, volatile s128 *, 0) = 0;
    M2C_FIELD(arg0, s128 *, 0x10) = 0;
    Octaword_fromText(&key, &D_006E32C0);
    M2C_FIELD(arg0, s128 *, 0x60) = 0;
    M2C_FIELD(arg0, f32 *, 0x84) = 10.0f;
    M2C_FIELD(arg0, s128 *, 0x40) = key.lo;
    M2C_FIELD(arg0, f32 *, 0x80) = 10.0f;
    M2C_FIELD(arg0, s128 *, 0x70) = 0;
    M2C_FIELD(arg0, s128 *, 0x50) = key.hi;
    M2C_FIELD(arg0, s128 *, 0x20) = 0;
    M2C_FIELD(arg0, s128 *, 0x30) = 0;
    M2C_FIELD(arg0, f32 *, 0x88) = 0.01f;
    M2C_FIELD(arg0, f32 *, 0x8C) = 1.0f;
}
