/* Handles a pickup being collected: restarts the matching group of pickups and
 * leaves a marker in the trail. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Pickup {
    u8 pad00[0x2C];
    s32 kind;
    u8 pad30[0x98 - 0x30];
    s32 steps;
    u8 pad9C[4];
    s128 position;
    s128 velocity;
    Vec up;
    u8 padD0[4];
    f32 fallSpeed;
    u8 padD8[0x129 - 0xD8];
    u8 attached;
    u8 pad12A;
    u8 timed;
    u8 pad12C;
    u8 animating;
    u8 pad12E[2];
    s32 frame;
    u8 pad134[0x140 - 0x134];
    s128 scale;
    u8 pad150[0x180 - 0x150];
    bool isShard() const { return (u32)kind < 3; }
    bool isRing() const { return (u32)(kind - 10) < 2; }
    void restart();
};
struct Marker {
    s128 position;
    s32 timer;
    s32 kind;
    u8 pad[0x30 - 0x18];
};
struct Trail {
    u8 pad[0x1C4];
    s32 last;
    u8 pad1C8[8];
    Marker markers[16];
};
struct Pool {
    u8 pad00[0x74];
    Pickup *records;
    s16 *order;
    s32 count;
    u8 pad80[0xB0 - 0x80];
    Trail trail;
    Pickup &active(s32 i) { return records[order[i]]; }
    void mark(s128 position, s32 kind)
    {
        Trail *base = &trail;
        s32 i = ++trail.last & 15;
        /* matching device: step the trail pointer by whole markers so the
         * marker offset stays in the store addresses. */
        Trail *slot = (Trail *)((Marker *)base + i);
        slot->markers[0].position = position;
        slot->markers[0].kind = kind;
        slot->markers[0].timer = 64;
    }
    void restartShards()
    {
        for (s32 i = 0; i < count; ++i) {
            Pickup &pickup = active(i);
            if (pickup.isShard())
                pickup.restart();
        }
    }
    void restartRings()
    {
        for (s32 i = 0; i < count; ++i) {
            Pickup &pickup = active(i);
            if (pickup.isRing())
                pickup.restart();
        }
    }
};
struct Visitor { u8 pad[0x48]; s32 type; };
struct Gauge { u8 pad[8]; f32 value, limit; };

extern "C" {
extern s32 D_0064991C;
extern u8 D_00698E48[];
s32 func_0036F508(void *, s32, s32);
s128 func_0044BD3C(f32, f32, f32, f32);
Gauge *func_0029157C();
s32 func_004D4CAC(Pickup *, Visitor *);
void func_004D3FFC(Pool *);
void func_004D40C4(Pool *);
void func_004D3AE8(Pool *self, Visitor *visitor, s32, s32 index);
}

inline void Pickup::restart()
{
    frame = 0;
    animating = 1;
    scale = func_0044BD3C(1.0f, 1.0f, 1.0f, 0.0f);
}

/* The unit y axis. */
static inline Vec yAxis()
{
    /* matching device: v starts unset; both VU0 instructions together write every lane. */
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}

void func_004D3AE8(Pool *self, Visitor *visitor, s32, s32 index)
{
    Pickup *pickup = &self->records[index];
    bool shard = pickup->isShard();
    bool ring = pickup->isRing();
    if (func_004D4CAC(pickup, visitor))
        return;
    pickup->steps = func_0036F508(D_00698E48, 10, 17);
    pickup->up = yAxis();
    pickup->fallSpeed = 12.0f;
    pickup->timed = 0;
    pickup->attached = 0;
    pickup->velocity = func_0044BD3C(0.0f, 0.8f, 0.0f, 0.0f);
    if (shard && visitor->type == 2) {
        func_004D3FFC(self);
        self->restartShards();
        switch (pickup->kind) {
        case 0:
            break;
        case 1:
            self->mark(pickup->position, pickup->kind);
            break;
        case 2:
            self->mark(pickup->position, pickup->kind);
            break;
        }
    }
    if (ring && visitor->type == 2) {
        func_004D40C4(self);
        self->restartRings();
        if (D_0064991C) {
            Gauge *gauge = func_0029157C();
            if (gauge->value <= gauge->limit || pickup->kind == 11)
                self->mark(pickup->position, 5);
            else
                self->mark(pickup->position, 4);
        }
    }
}
