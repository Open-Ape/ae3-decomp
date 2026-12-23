#include "common.h"

/* Picks up every item near the player and raises the matching counter up to its limit. */
struct Name { u128 lo, hi; };
struct Counter {
    s16 value, limit, unk4;
};
struct Player {
    u8 pad0[0x1D6];
    Counter counters[3];
    u8 pad1E8[0x28];
    u128 position; /* 210 */
    u8 pad220[0x4E0];
    s32 state; /* 700 */
    u8 pad704[8];
    s32 count; /* 70C */
};
struct Progress {
    u8 pad0[0x24];
    s32 flags;
};

extern "C" {
extern Progress D_00693A28;
void func_002C3330(u128 position, s32 kind);
void func_002C4940();
s32 func_002C4960(u128 position);
u128 func_002C4998();
u128 func_002C4A44();
void Octaword_fromText(Name *, const char *);
s32 func_0036252C(const Name *, u128, s32, s32, s32, s32, s32, f32);
void func_0054F7A4(Player *, s32);
}

/* matching device: both helpers take the fields by reference, to keep the retail reloads. */
static inline bool canAdd(const s16 &value, const s16 &limit)
{
    if (limit >= 0 && value < limit)
        return true;
    return false;
}

static inline void add(s16 &value, const s16 &limit, s32 n)
{
    if (value >= 0 && limit >= 0) {
        value += n;
        if (value > limit)
            value = limit;
    }
}

extern "C" void func_002E30AC(Player *self)
{
    s32 kind = 0;
    if (self->state == 15)
        return;
    s32 item;
    func_002C4940();
    while ((item = func_002C4960(self->position)) >= 0) {
        s32 taken = 0;
        if (item == 0)
            continue;
        switch (item) {
        case 1:
            kind = 1;
            if (canAdd(self->counters[0].value, self->counters[0].limit)) {
                add(self->counters[0].value, self->counters[0].limit, 15);
                taken = 1;
            }
            break;
        case 2:
            kind = 2;
            if (canAdd(self->counters[1].value, self->counters[1].limit)) {
                add(self->counters[1].value, self->counters[1].limit, 3);
                taken = 1;
            }
            break;
        case 3:
            kind = 3;
            if (canAdd(self->counters[2].value, self->counters[2].limit)) {
                add(self->counters[2].value, self->counters[2].limit, 3);
                taken = 1;
            }
            break;
        case 4:
            kind = 0;
            if (self->count < 10) {
                func_0054F7A4(self, 2);
                taken = 1;
            }
            break;
        case 5:
            D_00693A28.flags |= 1;
            taken = 1;
            kind = 5;
            break;
        }
        if (taken) {
            func_002C3330(func_002C4A44(), kind * 2);
            Name name;
            Octaword_fromText(&name, "MGS_ssk_vo_itemget");
            func_0036252C(&name, self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
        } else {
            func_002C3330(func_002C4998(), kind * 2 + 1);
        }
    }
}
