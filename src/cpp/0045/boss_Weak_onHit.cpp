// Handles a hit message: unless it comes from the ignored sender, stores the hit in the ring of the last eight and,
// when it is strong enough and the object is not already in state 2, stops the current effects, shows the hit and
// passes it on to the client.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: the 128-bit compare tail (ppach, nor, sltiu) in asm, as in the 128-bit recipe. */
static inline s32 Equal(v4si a, v4si b)
{
    v4si bits = __builtin_mips5900_pceqw(a, b);
    s32 result;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

struct Name {
    v4si lo, hi;
};
struct Sender {
    u8 pad[0x10];
    Name name;
    bool is(const Name &o) const { return Equal(name.lo, o.lo) && Equal(name.hi, o.hi); }
};
struct Matrix { s128 row[4]; };
struct Hit {
    s128 position, direction;
    f32 strength;
    u8 pad24[0x2C];
};
struct Ring {
    Hit hits[8];
    s32 index;
};
struct boss_Weak;
struct Client;
struct ObjectTable {
    u8 pad[0x2C];
    Matrix (*matrix)(boss_Weak *);
};
struct ClientTable {
    u8 pad[0x18];
    s32 (*notify)(Client *, boss_Weak *, s32, const Hit *);
};
struct Client { ClientTable *vt; };
struct boss_Weak {
    ObjectTable *vt;
    u8 pad4[0x48];
    u32 mode;
    u8 pad50[8];
    s32 state;
    u8 pad5C[0x84];
    void *model;
    u8 padE4[0x40];
    Client *client;
    u8 pad128[0x44];
    u8 timer[0x24], effect[0x1C0], trail[0x80];
    Ring ring;
    bool enabled() const { return mode < 2; }
};

extern "C" {
extern const char D_006BAFA0[];
Name Octaword_fromText(const char *);
s32 func_0044BE58(Ring *, const Hit *);
void func_00239630(void *);
void func_0027651C(void *, s32);
void func_0010CD14(void *);
void func_0020D244(s128, s128, f32, f32);
s32 boss_Weak_onHit(boss_Weak *self, const Sender *sender, s32 part, const Hit *hit);
}

s32 boss_Weak_onHit(boss_Weak *self, const Sender *sender, s32 part, const Hit *hit)
{
    if (!self->enabled())
        return 0;
    if (sender->is(Octaword_fromText(D_006BAFA0)))
        return 0;
    Ring *ring = &self->ring;
    if (!func_0044BE58(ring, hit))
        return 0;
    ring->hits[ring->index] = *hit;
    self->ring.index = self->ring.index == 7 ? 0 : self->ring.index + 1;
    if (hit->strength <= 4.0f || self->state == 2)
        return 0;
    func_00239630(self->timer);
    func_0027651C(self->model, 0);
    func_0010CD14(self->effect);
    func_0010CD14(self->trail);
    s128 position = hit->position;
    func_0020D244(self->vt->matrix(self).row[3], position, 3.0f, 3.0f);
    return self->client->vt->notify(self->client, self, 0, hit);
}
