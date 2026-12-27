/* matching device: -mvu0-use-vf1-vf31 enables the packed position sum. */
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Name {
    s128 q[2];
};

/* The pointer loads and the vector and name references imply these offsets. */
struct Body {
    u8 pad0[0x30];
    v4sf pos;
    u8 pad40[0x5B0 - 0x40];
    Name name;
};

struct Inner {
    u8 pad0[0x14];
    Body *body;
};

struct State_warpout {
    u8 pad0[0x14];
    Inner *inner;
};

extern "C" {
struct Result { s16 first, second; };
Result *effects_playAt(Result *, s128 *, m2c_ee_v4si);
}

extern "C" void State_warpout_onFirstUpdate(State_warpout *self)
{
    Result result;
    Body *body = self->inner->body;
    /* matching device: pack the Y offset before loading the base position. */
    s128 xy = m2c_ee_ppacw_bits(20.0f, 0.0f);
    /* matching device: pack the high pair after the Y offset. */
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    v4sf offset = (v4sf)m2c_ee_ppacw(zw, xy);

    /* matching device: keep vf1 available for the following position load. */
    __asm__("" : "+j"(offset) : : "vf1");
    /* matching device: use vf1 as the base and sum. */
    register v4sf base asm("vf1") = body->pos;
    Name name = body->name;
    base = __builtin_mips5900_vadd(15, base, offset, base);
    /* matching device: finish copying the name before moving the sum from vf1 to a2. */
    __asm__("" : "+j"(base) : "m"(name.q[1]), "j"(offset));
    effects_playAt(&result, name.q, (m2c_ee_v4si)(u128)base);
}
