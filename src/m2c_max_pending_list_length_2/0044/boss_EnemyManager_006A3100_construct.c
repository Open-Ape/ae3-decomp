/* matching device: --param max-pending-list-length=2 preserves the receiver and return address order. */
#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void boss_bossBase_construct_base(void *, const void *, s128, s32);
s32 func_0010B1AC(void);
s32 func_001C07A8(void **, s32);
s32 func_001C0810(void);
s32 func_00246F88(void *, s32);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void func_00442274(s32);
extern M2C_UNK boss_EnemyManager_006A3100_vtable;
extern const char D_006B8B70[];
extern M2C_UNK D_006B8B80;

void boss_EnemyManager_006A3100_construct(void *owner) {
    Name name;
    s128 pair;
    s32 *first;
    s32 *second;
    s32 handle;
    s32 i;
    s32 j;
    void *settings;

    /* matching device: form the zero pair in t7. */
    register s32 zero asm("t7") = 0;
    const char *text = D_006B8B70;
    pair = m2c_ee_ppacw_bits(zero, zero);
    /* matching device: move the receiver before the return address spill. */
    asm("" : "+r"(pair) : "r"(owner));
    name = Octaword_fromText(text);
    /* matching device: keep the first pair live through the name call. */
    __asm__ volatile("" : "+r"(pair));
    boss_bossBase_construct_base(owner, &name, m2c_ee_ppacw_bits(pair, pair), 6);
    first = owner + 0x128;
    i = 7;
    M2C_FIELD(owner, M2C_UNK **, 0) = &boss_EnemyManager_006A3100_vtable;
    M2C_FIELD(owner, void **, 0x124) = (void *) ((s8 *)&boss_EnemyManager_006A3100_vtable + 0x4C);
    do {
        *first = 0;
        i -= 1;
        first += 2;
    } while (i != -1);
    second = owner + 0x188;
    j = 0xF;
    do {
        *second = 0;
        j -= 1;
        second += 2;
    } while (j != -1);
    handle = func_00246F88(&D_006B8B80, func_001C0810());
    settings = (void *)func_001C07A8((void **)handle, func_0010B1AC());
    M2C_FIELD(owner, f32 *, 0x250) = M2C_FIELD(settings, f32 *, 0x20);
    M2C_FIELD(owner, s32 *, 0x24C) = M2C_FIELD(settings, s32 *, 0xB8);
    M2C_FIELD(owner, f32 *, 0x254) = M2C_FIELD(settings, f32 *, 0x24);
    M2C_FIELD(owner, f32 *, 0x258) = M2C_FIELD(settings, f32 *, 0x60);
    M2C_FIELD(owner, f32 *, 0x25C) = M2C_FIELD(settings, f32 *, 0x94);
    M2C_FIELD(owner, f32 *, 0x260) = M2C_FIELD(settings, f32 *, 0x70);
    M2C_FIELD(owner, f32 *, 0x264) = M2C_FIELD(settings, f32 *, 0x80);
    M2C_FIELD(owner, s32 *, 0x248) = 0;
    func_00442274((s32)owner);
}
