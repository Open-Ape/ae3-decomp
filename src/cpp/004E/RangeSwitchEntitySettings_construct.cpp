/* Resets the effect settings: empty names, the two default effect names and the starting values. */
#include "m2c_ee_packed.h"

struct Name {
    s128 lo, hi;
    void clear() { lo = 0; hi = 0; }
};

/* The members follow the stores of the reset. Their meaning is unknown. */
struct Settings {
    Name f000;
    Name f020;
    Name f040;
    Name f060;
    Name f080;
    Name f0A0;
    Name f0C0;
    Name f0E0;
    f32 f100;
    u8 pad104[0xC];
    s128 f110;
    u8 pad120[0x40];
    u8 f160;
    u8 pad161[0x3];
    /* matching device: the union keeps this store in order with the byte stores. */
    union { s32 value; u8 bytes[4]; } f164;
    f32 f168;
    u8 pad16C[0x4];
    Name f170;
    Name f190;
    Name f1B0;
    Name f1D0;
    Name f1F0;
    Name f210;
    Name f230;
    Name f250;
    Name f270;
    s128 f290;
    s128 f2A0;
    s128 f2B0;
    s128 f2C0;
    u8 f2D0;
    u8 pad2D1[0x3];
    f32 f2D4;
    f32 f2D8;
    f32 f2DC;
    f32 f2E0;
    u8 pad2E4[0xC];
    Name f2F0;
    Name f310;
    Name f330;
    Name f350;
    u8 f370;
    u8 f371;
    u8 f372;
    u8 f373;
    f32 f374;
    u8 pad378[0x8];
    Name f380;
    Name f3A0;
    Name f3C0;
    Name f3E0;
    f32 f400;
    f32 f404;
    f32 f408;
    f32 f40C;
    Name f410;
    Name f430;
    Name f450;
    Name f470;
    u8 f490;
    u8 f491;
    u8 f492;
    u8 f493;
    u8 pad494[0xC];
    Name f4A0;
    Name f4C0;
    Name f4E0;
    Name f500;
    Name f520;
    u8 f540;
    u8 pad541[0xF];
    Name f550;
    Name f570;
};

extern "C" {
extern const char D_006E1C28[], D_006E3400[], D_006E3410[];
void Octaword_fromText(Name *, const char *);
}

extern "C" void RangeSwitchEntitySettings_construct(Settings *self)
{
    Name key;
    self->f372 = 0;
    self->f000.clear();
    self->f3C0.clear();
    f32 two = 2.0f;
    self->f168 = two;
    /* matching device: store the scale before the plain flags. The outputs are padding. */
    asm("" : "=m"(self->pad16C)
        : "m"(self->f372), "m"(self->f168), "m"(self->f373), "m"(self->f2D0), "m"(self->f164), "m"(self->f160));
    self->f373 = 0;
    self->f2D0 = 0;
    self->f164.value = 0;
    /* matching device: store the cleared name before the last flag. */
    asm("" : "=m"(self->pad378) : "m"(self->f3C0), "m"(self->f160));
    self->f160 = 0;
    f32 zero = 0.0f;
    /* matching device: clear the local name after the stores above and keep both constants live. */
    asm("" : "=m"(key) : "m"(*self), "f"(zero), "f"(two));
    key.clear();
    self->f040.clear();
    self->f060.clear();
    self->f020.clear();
    self->f0E0.clear();
    self->f0C0.clear();
    self->f3E0.clear();
    Octaword_fromText(&key, D_006E1C28);
    self->f100 = 1.0f;
    self->f290 = 0;
    self->f080 = key;
    self->f110 = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
    self->f2A0 = 0;
    self->f2B0 = 0;
    self->f2C0 = 0;
    self->f0A0.clear();
    self->f250.clear();
    self->f230.clear();
    self->f210.clear();
    self->f2D8 = 1.0f;
    self->f1F0.clear();
    self->f1D0.clear();
    self->f1B0.clear();
    self->f2D4 = 0.01f;
    self->f190.clear();
    self->f170.clear();
    self->f270.clear();
    key.clear();
    self->f370 = 0;
    self->f371 = 1;
    self->f350.clear();
    self->f330.clear();
    self->f2E0 = 1.0f;
    self->f2DC = 0.3f;
    self->f310.clear();
    self->f2F0.clear();
    self->f374 = zero;
    Octaword_fromText(&key, D_006E3400);
    self->f380 = key;
    Octaword_fromText(&key, D_006E3410);
    self->f404 = zero;
    self->f3A0.clear();
    self->f470.clear();
    self->f490 = 0;
    self->f450.clear();
    self->f550 = key;
    self->f430.clear();
    self->f410.clear();
    self->f4E0.clear();
    self->f400 = 10000.0f;
    self->f4C0.clear();
    self->f408 = -1.0f;
    self->f491 = 0;
    self->f500.clear();
    self->f40C = zero;
    self->f492 = 0;
    self->f493 = 0;
    self->f520.clear();
    self->f4A0.clear();
    self->f540 = 1;
    self->f570.clear();
}
