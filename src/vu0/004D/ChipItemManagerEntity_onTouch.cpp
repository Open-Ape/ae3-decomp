/* Handles a pickup being collected: restarts the matching group of pickups and
 * leaves a marker in the trail. */
#include "game/entity/ChipItemManagerEntity.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

static inline bool isShard(const ChipItem &item) { return (u32)item.kind < 3; }
static inline bool isRing(const ChipItem &item) { return (u32)(item.kind - 10) < 2; }
struct Gauge { u8 pad[8]; f32 value, limit; };

extern "C" {
extern s32 D_0064991C;
extern u8 D_00698E48[];
s32 func_0036F508(void *, s32, s32);
s128 func_0044BD3C(f32, f32, f32, f32);
Gauge *func_0029157C();
s32 func_004D4CAC(ChipItem *, Entity *);
void func_004D3FFC(ChipItemManagerEntity *);
void func_004D40C4(ChipItemManagerEntity *);
void ChipItemManagerEntity_onTouch(ChipItemManagerEntity *self, Entity *visitor, s32, s32 index);
}

static inline void restart(ChipItem &item)
{
    item.frame = 0;
    item.animating = 1;
    *(s128 *)&item.scale = func_0044BD3C(1.0f, 1.0f, 1.0f, 0.0f);
}

static inline ChipItem &active(ChipItemManagerEntity *self, s32 i) { return self->chips[self->used[i]]; }

static inline void mark(ChipItemManagerEntity *self, s128 position, s32 kind)
{
    ChipItemMarkers *base = &self->markers;
    s32 i = ++self->markers.last & 15;
    /* matching device: step the trail pointer by whole markers so the
     * marker offset stays in the store addresses. */
    ChipItemMarkers *slot = (ChipItemMarkers *)((ChipItemMarker *)base + i);
    slot->markers[0].position = (simd::Vector)position;
    slot->markers[0].kind = kind;
    slot->markers[0].timer = 64;
}

static inline void restartShards(ChipItemManagerEntity *self)
{
    for (s32 i = 0; i < self->usedCount; ++i) {
        ChipItem &pickup = active(self, i);
        if (isShard(pickup))
            restart(pickup);
    }
}

static inline void restartRings(ChipItemManagerEntity *self)
{
    for (s32 i = 0; i < self->usedCount; ++i) {
        ChipItem &pickup = active(self, i);
        if (isRing(pickup))
            restart(pickup);
    }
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

void ChipItemManagerEntity_onTouch(ChipItemManagerEntity *self, Entity *visitor, s32, s32 index)
{
    ChipItem *pickup = &self->chips[index];
    bool shard = isShard(*pickup);
    bool ring = isRing(*pickup);
    if (func_004D4CAC(pickup, visitor))
        return;
    pickup->steps = func_0036F508(D_00698E48, 10, 17);
    pickup->up = yAxis();
    pickup->fallSpeed = 12.0f;
    pickup->timed = 0;
    pickup->attached = 0;
    *(s128 *)&pickup->velocity = func_0044BD3C(0.0f, 0.8f, 0.0f, 0.0f);
    if (shard && visitor->kind == 2) {
        func_004D3FFC(self);
        restartShards(self);
        switch (pickup->kind) {
        case 0:
            break;
        case 1:
            mark(self, (s128)pickup->position, pickup->kind);
            break;
        case 2:
            mark(self, (s128)pickup->position, pickup->kind);
            break;
        }
    }
    if (ring && visitor->kind == 2) {
        func_004D40C4(self);
        restartRings(self);
        if (D_0064991C) {
            Gauge *gauge = func_0029157C();
            if (gauge->value <= gauge->limit || pickup->kind == 11)
                mark(self, (s128)pickup->position, 5);
            else
                mark(self, (s128)pickup->position, 4);
        }
    }
}
