#include "m2c_ee_packed.h"

/* matching device: the float view keeps the packet writes ahead of the size loads. */
union Qword {
    s128 q;
    f32 f[4];
};

/* Layout inferred from the packet calls and from the script in func_002BDA38. */
struct Sprite {
    s128 position;
    f32 u0, v0, u1, v1;
    f32 width, height;
    u8 pad28[8];
    s16 color[4];
};

struct Particle {
    u8 pad0[0x70];
    Sprite sprite;
};

struct Key {
    s32 word0;
    void *data;
    s32 count;
    s32 padC[5];
};

struct Graphics {
    u8 pad[0x2C];
    void *table;
};

struct Color {
    s128 q;
    Color(f32 r, f32 g, f32 b, f32 a)
    {
        s128 rg = m2c_ee_ppacw_bits(g, r);
        s128 ba = m2c_ee_ppacw_bits(a, b);
        q = m2c_ee_ppacw(ba, rg);
    }
};

extern "C" {
extern Graphics *D_00649434;
extern s32 D_007406F8;
Qword *func_003B2E28(Qword *, void *, f32, f32);
Qword *func_003B2D90(Qword *, const void *);
Qword *func_003B2F98(Qword *, const s128 *, const s128 *);
void func_003AFC08(Key *);
void *func_003B7A00(void *, Key *);
void func_003B76D0(void *, void *);
Qword *func_003B7740(void *, f32);
s32 func_003AFB68(void *, s32);
Qword *func_003AFE00(Qword *, s32);
Qword *func_002BF4B0(Qword *, void *);
Qword *func_002BF054(Qword *, void *);
void func_003B7798(void *, Qword *);
}

/* matching device: each packet quadword joins two 64-bit values in a fresh register. */
static inline s128 join(u64 lo, u64 hi)
{
    s128 q;
    asm volatile("pcpyld %0,%1,%2" : "=r"(q) : "r"(hi), "r"(lo));
    return q;
}

/* Sets one GS register: a DMA tag with FLUSH and DIRECT, a GIF tag for A+D, then the register. */
static inline Qword *setRegister(Qword *packet, u64 reg, u64 value)
{
    packet[0].q = join(0x10000002, 0x5000000211000000ULL);
    packet[1].q = join(0x1000000000008001ULL, 0xE);
    packet[2].q = join(value, reg);
    return packet + 3;
}

/* Draws the sprite twice, with the ALPHA_1 values 0x8000000044 and 0x8000000048. */
extern "C" Qword *func_002BDD28(Qword *packet, void *view, Particle *particle)
{
    /* matching device: take this address before the packet writes. */
    const s128 *position = &particle->sprite.position;
    /* The scale is one step below 1.0f / 255.0f. */
    Color color(particle->sprite.color[0] * 0.0039215684f, particle->sprite.color[1] * 0.0039215684f,
                particle->sprite.color[2] * 0.0039215684f, particle->sprite.color[3] * 0.0039215684f);
    packet = setRegister(packet, 0x47, 0x53001); /* TEST_1 */
    packet = setRegister(packet, 0x42, 0x8000000044ULL);
    packet = func_003B2E28(packet, view, particle->sprite.width, particle->sprite.height);
    packet = func_003B2D90(packet, &particle->sprite.u0);
    packet = func_003B2F98(packet, position, &color.q);
    packet = setRegister(packet, 0x42, 0x8000000048ULL);
    return func_003B2F98(packet, position, &color.q);
}

/* Draws an object with the primitive settings taken from PRMODE, then switches back to PRIM. */
extern "C" void func_002BF978(void *self)
{
    Key key;
    void *table = D_00649434->table;
    func_003AFC08(&key);
    key.count = 5;
    key.data = &D_007406F8;
    void *entry = func_003B7A00(table, &key);
    func_003B76D0(table, entry);
    Qword *packet = func_003B7740(table, 0.0f);
    packet = func_003AFE00(packet, func_003AFB68(entry, 3));
    packet = setRegister(packet, 0x1A, 0); /* PRMODECONT */
    packet = setRegister(packet, 0x1B, 0x58); /* PRMODE */
    packet = func_002BF4B0(packet, self);
    packet = func_002BF054(packet, self);
    packet = setRegister(packet, 0x1A, 1);
    func_003B7798(table, packet);
}
