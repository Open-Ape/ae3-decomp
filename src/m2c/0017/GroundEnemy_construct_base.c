#include "common.h"
#include "m2c_macros.h"

/* Inferred table pointers and a shared 64-bit sequence counter. */
extern u8 GroundEnemy_vtable[], zak_gnd_Tracer_vtable[];
extern void *D_0072CA00;
extern s8 D_0072CA80;
extern u64 D_006A2F28;
s32 zak_gnd_Machine_initialState(void);
void Matrix_construct(void *);
void ClutAnimation_construct(void *);
void boss_HitHistory_construct(void *);
void Zenmai_construct(void *);
void EnemyDebris_construct(void *);

/* matching device: inline the shared initializer at both entry points. */
static inline __attribute__((always_inline)) void initObject(u8 *self)
{
    s128 zero;
    u8 *entry;
    s32 remaining;
    s32 count;
    s32 single;
    s32 last;
    u64 sequence;
    u8 *item;
    u8 *slot;
    u8 *pair;

    M2C_FIELD(self, s32 *, 0x74) = 0;
    M2C_FIELD(self, void **, 0) = GroundEnemy_vtable;
    if (D_0072CA80 == 0) {
        D_0072CA00 = zak_gnd_Tracer_vtable;
        D_0072CA80 = 1;
    }

    entry = self + 0x610;
    remaining = 0;
    M2C_FIELD(self, void ***, 0x7C) = &D_0072CA00;
    M2C_FIELD(self, s32 *, 0x78) = zak_gnd_Machine_initialState();
    M2C_FIELD(self, s32 *, 0x80) = 0;
    M2C_FIELD(self, s32 *, 0x160) = 0;
    M2C_FIELD(self, s32 *, 0x168) = 0;
    Matrix_construct(self + 0x170);
    Matrix_construct(self + 0x1B0);
    Matrix_construct(self + 0x200);
    M2C_FIELD(self, s32 *, 0x274) = 0;
    M2C_FIELD(self, s16 *, 0x270) = -1;
    M2C_FIELD(self, s16 *, 0x272) = -1;
    ClutAnimation_construct(self + 0x278);
    ClutAnimation_construct(self + 0x2D0);

    M2C_FIELD(self, s32 *, 0x350) = 0;
    zero = 0;
    /* matching device: advance the shared counter in t7 and retain its previous value for this object. */
    register u64 old asm("t7") = D_006A2F28;
    M2C_FIELD(self, s128 *, 0x330) = zero;
    M2C_FIELD(self, s128 *, 0x340) = zero;
    sequence = old;
    asm("" : "+r"(old), "+r"(sequence));
    M2C_FIELD(self, s128 *, 0x360) = zero;
    D_006A2F28 = old + 1;
    M2C_FIELD(self, u64 *, 0x370) = sequence;
    boss_HitHistory_construct(self + 0x380);
    do {
        remaining -= 1;
        Zenmai_construct(entry);
        entry += 0xD0;
    } while (remaining != -1);

    item = self + 0x6E0;
    count = 1;
    do {
        M2C_FIELD(item, s32 *, 0) = 0;
        count -= 1;
        M2C_FIELD(item, s8 *, 9) = 0;
        item += 0x1C;
    } while (count != -1);

    entry = self + 0x720;
    remaining = 0;
    do {
        M2C_FIELD(entry, s32 *, 0) = 0;
        remaining -= 1;
        Matrix_construct(entry + 0x10);
        M2C_FIELD(entry, s32 *, 0x50) = 0;
        entry += 0x60;
    } while (remaining != -1);

    slot = self + 0x780;
    single = 0;
    do {
        M2C_FIELD(slot, s32 *, 0) = 0;
        single -= 1;
        M2C_FIELD(slot, s8 *, 9) = 0;
        slot += 0xC;
    } while (single != -1);

    entry = self + 0x790;
    remaining = 2;
    do {
        M2C_FIELD(entry, s32 *, 0) = 0;
        remaining -= 1;
        Matrix_construct(entry + 0x10);
        entry += 0x60;
    } while (remaining != -1);

    pair = self + 0x8B0;
    last = 0;
    do {
        M2C_FIELD(pair, s32 *, 0) = 0;
        M2C_FIELD(pair, s16 *, 0x14) = -1;
        last -= 1;
        M2C_FIELD(pair, s16 *, 0x16) = -1;
        pair += 0x18;
    } while (last != -1);
    EnemyDebris_construct(self + 0x8C8);
    /* matching device: retain the final call and return sequence. */
    asm("");
}

/* Initializes the ground enemy base subobject, including its state machine, animation data, hit history and attachments. */
void GroundEnemy_construct_base(u8 *self)
{
    initObject(self);
}

/* Prepares an ordinary robot that walks on the ground: function tables, first state, empty hit history and timers,
 * before its model is loaded. */
void GroundEnemy_construct(u8 *self)
{
    initObject(self);
}
