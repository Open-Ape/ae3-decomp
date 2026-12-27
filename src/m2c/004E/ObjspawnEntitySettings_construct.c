#include "common.h"
#include "m2c_macros.h"

/* The two quadwords at 0xE0 receive the name built in the cleared temporary. */
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
extern const char D_006E33C8[];

/* Start values for the settings of an object that makes others: a barrel of radius 10 every 3 seconds. */
void ObjspawnEntitySettings_construct(void *arg0)
{
    Name tmp;
    M2C_FIELD(arg0, f32 *, 0x140) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x148) = 3.0f;
    M2C_FIELD(arg0, s128 *, 0) = 0;
    M2C_FIELD(arg0, f32 *, 0x144) = 0.7f;
    M2C_FIELD(arg0, s128 *, 0x10) = 0;
    tmp.a = 0;
    tmp.b = 0;
    M2C_FIELD(arg0, s128 *, 0x100) = 0;
    M2C_FIELD(arg0, s128 *, 0x110) = 0;
    M2C_FIELD(arg0, s128 *, 0x120) = 0;
    M2C_FIELD(arg0, s128 *, 0x130) = 0;
    M2C_FIELD(arg0, s128 *, 0x160) = 0;
    M2C_FIELD(arg0, s128 *, 0x170) = 0;
    M2C_FIELD(arg0, s128 *, 0xC0) = 0;
    M2C_FIELD(arg0, s128 *, 0xD0) = 0;
    M2C_FIELD(arg0, s128 *, 0xA0) = 0;
    M2C_FIELD(arg0, s128 *, 0xB0) = 0;
    M2C_FIELD(arg0, s128 *, 0x80) = 0;
    M2C_FIELD(arg0, s128 *, 0x90) = 0;
    M2C_FIELD(arg0, s128 *, 0x60) = 0;
    M2C_FIELD(arg0, s128 *, 0x70) = 0;
    M2C_FIELD(arg0, s128 *, 0x40) = 0;
    M2C_FIELD(arg0, s128 *, 0x50) = 0;
    M2C_FIELD(arg0, s128 *, 0x20) = 0;
    M2C_FIELD(arg0, s128 *, 0x30) = 0;
    tmp = Octaword_fromText(D_006E33C8);
    M2C_FIELD(arg0, f32 *, 0x154) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x180) = 1.0f;
    M2C_FIELD(arg0, s128 *, 0xE0) = tmp.a;
    M2C_FIELD(arg0, s128 *, 0xF0) = tmp.b;
    M2C_FIELD(arg0, f32 *, 0x14C) = 10.0f;
    M2C_FIELD(arg0, _Bool *, 0x150) = 0;
}
