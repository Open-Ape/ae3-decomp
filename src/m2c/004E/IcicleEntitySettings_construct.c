#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
extern const char D_006E3338[];
extern const char D_006E3348[];

/* Start values for the settings of a falling icicle: its model and sound, radius 200, falls by itself. */
void IcicleEntitySettings_construct(void *arg0) {
    Name name;
    s128 zero;

    M2C_FIELD(arg0, f32 *, 0x84) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x88) = 1.0f;
    zero = 0;
    M2C_FIELD(arg0, f32 *, 0x80) = 200.0f;
    M2C_FIELD(arg0, s128 *, 0) = zero;
    M2C_FIELD(arg0, s128 *, 0x10) = zero;
    name.a = zero;
    name.b = zero;
    M2C_FIELD(arg0, s128 *, 0x40) = zero;
    M2C_FIELD(arg0, s128 *, 0x50) = zero;
    M2C_FIELD(arg0, s128 *, 0x20) = zero;
    M2C_FIELD(arg0, s128 *, 0x30) = zero;
    name = Octaword_fromText(D_006E3338);
    M2C_FIELD(arg0, _Bool *, 0x8D) = 0;
    M2C_FIELD(arg0, s128 *, 0x60) = name.a;
    M2C_FIELD(arg0, s128 *, 0x70) = name.b;
    M2C_FIELD(arg0, _Bool *, 0x8C) = 1;
    name = Octaword_fromText(D_006E3348);
    M2C_FIELD(arg0, s128 *, 0x90) = name.a;
    M2C_FIELD(arg0, s128 *, 0xA0) = name.b;
}
