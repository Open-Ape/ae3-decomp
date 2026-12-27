// Resets the camera state: no current camera, no previous camera name, no blend in progress, view vectors at the
// origin and no shake. Field names are inferred from the camera step (cameras_step).
#include "common.h"
#include "m2c_ee_packed.h"

struct Vec4 {
    s128 q;
    Vec4() {}
    Vec4(f32 x, f32 y, f32 z, f32 w) { q = m2c_ee_vec4_bits(x, y, z, w); }
};

/* A 32-byte string, cleared and copied as two quadwords. */
struct Name {
    union {
        u128 q[2];
        char text[32];
    };
    Name()
    {
        q[0] = 0;
        q[1] = 0;
    }
};

struct Shake {
    Vec4 target, position;
    f32 duration, time;
    f32 offset, amplitude, frequency;
    void stop()
    {
        time = 0.0f;
        offset = 0.0f;
    }
};

extern "C" {
extern bool D_00647A70;
extern void *D_00647A84;
extern Name D_00647A90;
extern f32 D_00647AB0, D_00647AE0, D_00647B20;
extern Vec4 D_00647AC0, D_00647AD0, D_00647AF0, D_00647B00;
extern Shake D_00647B30;

void cameras_initialize(void)
{
    D_00647A84 = 0;
    D_00647A90 = Name();
    D_00647AB0 = 0.0f;
    D_00647AC0 = D_00647AD0 = D_00647AF0 = D_00647B00 = Vec4(0.0f, 0.0f, 0.0f, 1.0f);
    D_00647AE0 = D_00647B20 = 0.0f;
    D_00647B30.stop();
    D_00647A70 = true;
}
}
