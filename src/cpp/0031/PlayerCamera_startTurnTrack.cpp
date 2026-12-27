#include "common.h"

typedef f32 (*Callback)(f32);
typedef long long v2di __attribute__((vector_size(16)));

/* Inferred from the stores and the two records at +0x430 and +0x44C. */
struct Record {
    f32 minimum;
    f32 time;
    Callback callback;
    u8 pad[4];
    f32 start, end, angle;
};

extern "C" f32 playerCamera_angleOf(f32, f32);

/* matching device: extract the low word of a packed vector before the FPU transfer. */
static inline f32 lowFloat(s128 v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* matching device: use the EE floating-point minimum instruction. */
static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=&f"(r) : "f"(a), "f"(b));
    return r;
}

/* Starts a track from the present yaw to a given direction; the camera then turns along it in the given seconds. */
extern "C" void PlayerCamera_startTurnTrack(u8 *self, Record *out, s128 v, Callback cb, f32 time)
{
    /* matching device: keep the upper pair in t7 and extract both lanes before the call. */
    register s128 upper asm("t7") = (s128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0);
    __asm__("" : "+r"(upper));
    f32 x = lowFloat(v), z = lowFloat(upper);
    __asm__("" : "+r"(z), "+r"(x));

    /* matching device: save the receiver before the callback and leave the z transfer in the delay slot. */
    register u8 *owner asm("s2") = self;
    f32 angleX = x;
    while (0) {}

    f32 angle = playerCamera_angleOf(z, angleX);
    f32 value = *(f32 *)(owner + 0x230);
    /* matching device: keep the minimum in f2 while writing the two copies of the initial value. */
    register f32 limit asm("$f2") = minimum(0.0f, time);
    __asm__("" : "+f"(limit));
    out->callback = cb;
    out->time = time;
    out->start = value;
    out->angle = angle;
    out->minimum = limit;
    out->end = value;
}
