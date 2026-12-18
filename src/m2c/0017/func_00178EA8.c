#include "common.h"
#include "m2c_macros.h"

/* Inferred table pointers and a shared 64-bit sequence counter. */
extern u8 D_006A6A70[], D_006A6AF0[];
extern void *D_0072CA00;
extern s8 D_0072CA80;
extern u64 D_006A2F28;
s32 func_004A11F0(void);
void func_00441F40(void *);
void func_0017CCB8(void *);
void func_004432CC(void *);
void func_004A14F0(void *);
void func_0020D104(void *);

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
    M2C_FIELD(self, void **, 0) = D_006A6A70;
    if (D_0072CA80 == 0) {
        D_0072CA00 = D_006A6AF0;
        D_0072CA80 = 1;
    }

    entry = self + 0x610;
    remaining = 0;
    M2C_FIELD(self, void ***, 0x7C) = &D_0072CA00;
    M2C_FIELD(self, s32 *, 0x78) = func_004A11F0();
    M2C_FIELD(self, s32 *, 0x80) = 0;
    M2C_FIELD(self, s32 *, 0x160) = 0;
    M2C_FIELD(self, s32 *, 0x168) = 0;
    func_00441F40(self + 0x170);
    func_00441F40(self + 0x1B0);
    func_00441F40(self + 0x200);
    M2C_FIELD(self, s32 *, 0x274) = 0;
    M2C_FIELD(self, s16 *, 0x270) = -1;
    M2C_FIELD(self, s16 *, 0x272) = -1;
    func_0017CCB8(self + 0x278);
    func_0017CCB8(self + 0x2D0);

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
    func_004432CC(self + 0x380);
    do {
        remaining -= 1;
        func_004A14F0(entry);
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
        func_00441F40(entry + 0x10);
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
        func_00441F40(entry + 0x10);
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
    func_0020D104(self + 0x8C8);
    /* matching device: retain the final call and return sequence. */
    asm("");
}

void func_00178EA8(u8 *self)
{
    initObject(self);
}

void func_0017907C(u8 *self)
{
    initObject(self);
}
