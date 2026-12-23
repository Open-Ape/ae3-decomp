#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
typedef struct { s128 row[4]; } Matrix;

void boss_bossBase_construct_base(void *, const void *, s128, s32);
s32 func_00103E60(void **, void *, void *);
Matrix func_00105710(s32, const void *);
s32 func_00105800(void);
void func_0010D0CC(void *, Matrix);
void func_0010D3DC(void *);
Name Octaword_fromText(const char *);
void func_0045A504(void *);
extern M2C_UNK boss_FlyingTatol_vtable;
extern M2C_UNK D_006BB7D0;
extern const char D_006BB7E0[];
extern M2C_UNK D_006BB7F0;
extern M2C_UNK D_006BB7F8;
extern M2C_UNK D_006BB808;
extern M2C_UNK D_006BB818;
extern M2C_UNK D_006BB828;
extern M2C_UNK D_006BB838;

void boss_FlyingTatol_construct(void *arg0) {
    struct { Name name; Matrix matrix; } frame;
    s128 initialPair;
    s128 pair;
    s128 vector;
    s32 i;
    s32 j;
    void *first;
    void *entry;
    void *other;

    /* matching device: form the zero pair in t7. */
    register s32 zero asm("t7") = 0;

    i = 3;
    initialPair = m2c_ee_ppacw_bits(zero, zero);
    first = arg0 + 0x130;
    frame.name = Octaword_fromText(D_006BB7E0);
    /* matching device: retain the address during the copy. */
    __asm__ volatile("" : : "r"(&frame.name));
    entry = first;
    boss_bossBase_construct_base(arg0, &frame.name, m2c_ee_ppacw_bits(initialPair, initialPair), 6);
    {
        /* matching device: stage the vtable address separately from the first loop. */
        M2C_UNK *value = &boss_FlyingTatol_vtable;
        M2C_FIELD(arg0, M2C_UNK **, 0) = value;
    }
    do {
        i -= 1;
        func_0010D3DC(entry);
        entry += 0xE0;
    } while (i != -1);
    other = arg0 + 0x4B0;
    j = 3;
    do {
        j -= 1;
        func_0010D3DC(other);
        other += 0xE0;
    } while (j != -1);
    func_0045A504(arg0);
    M2C_FIELD(arg0, s32 *, 0xDC) = func_00103E60(arg0, &D_006BB7D0, &D_006BB7F0);
    M2C_FIELD(arg0, s32 *, 0x124) = func_00103E60(arg0, &D_006BB7D0, &D_006BB7F8);

    s32 zero2 = 0;
    pair = m2c_ee_ppacw_bits(zero2, zero2);

    s32 one = 1;
    vector = m2c_ee_ppacw(pair, pair);
    M2C_FIELD(arg0, u8 *, 0x79) = one;
    M2C_FIELD(arg0, u8 *, 0x7A) = one;
    M2C_FIELD(arg0, s128 *, 0xF0) = vector;
    M2C_FIELD(arg0, s32 *, 0x12C) = func_00103E60(arg0, &D_006BB7D0, (void *)func_00105800());

    frame.matrix = func_00105710(M2C_FIELD(arg0, s32 *, 0xDC), &D_006BB808);
    func_0010D0CC(first, frame.matrix);
    frame.matrix = func_00105710(M2C_FIELD(arg0, s32 *, 0xDC), &D_006BB818);
    func_0010D0CC(arg0 + 0x210, frame.matrix);
    frame.matrix = func_00105710(M2C_FIELD(arg0, s32 *, 0xDC), &D_006BB828);
    func_0010D0CC(arg0 + 0x2F0, frame.matrix);
    frame.matrix = func_00105710(M2C_FIELD(arg0, s32 *, 0xDC), &D_006BB838);
    func_0010D0CC(arg0 + 0x3D0, frame.matrix);
}
