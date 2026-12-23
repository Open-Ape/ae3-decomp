#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void boss_bossBase_construct_base(void *, const void *, s128, s32);
void func_001043E8(void *, s32, u8);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void func_00443490(void *);
void boss_Floar_construct(void *, s32);
extern M2C_UNK boss_LiftField_vtable;
extern const char D_006C00F0[];

void boss_LiftField_construct(void *arg0) {
    Name name;
    s128 pair;
    s128 vector;
    void **slots;
    s32 index;
    void *item;
    u8 *entry;
    s32 remaining;
    s32 next;

    /* matching device: form the zero pair in t7. */
    register s32 zero asm("t7") = 0;
    /* matching device: initialize the loop counter in s1 before packing. */
    register s32 count asm("s1") = 8;
    asm("" : "+r"(count));
    remaining = count;
    pair = m2c_ee_ppacw_bits(zero, zero);

    vector = m2c_ee_ppacw(pair, pair);
    name = Octaword_fromText(D_006C00F0);
    entry = arg0 + 0x150;
    boss_bossBase_construct_base(arg0, &name, vector, 6);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &boss_LiftField_vtable;
    do {
        remaining -= 1;
        func_00443490(entry);
        entry += 0x50;
    } while (remaining != -1);
    next = 0;
    slots = arg0 + 0x124;
    do {
        item = _Znwj(0x280);
        index = next;
        next += 1;
        boss_Floar_construct(item, index);
        *slots = item;
        slots++;
    } while (next < 9);
    M2C_FIELD(arg0, _Bool *, 0x7A) = 1;
    M2C_FIELD(arg0, _Bool *, 0x79) = 1;
    M2C_FIELD(arg0, f32 *, 0x148) = 0.4f;
    func_001043E8(arg0, 1, 1);
}
