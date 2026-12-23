#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void func_001E7510(void *, s128);
s32 func_001E8BE8();
void func_001F0268(void *);
typedef struct {
    s128 a, b;
} Name;
Name Octaword_fromText(const char *);
s32 func_003704E8(s32);
s32 func_0037052C(s32);
extern M2C_UNK D_006DBE98;
extern M2C_UNK D_006DBEA0;
extern s32 D_0073A1A8;

/* matching device: allow scalar inputs to ppacw */
#define EE_ppacw(a, b) m2c_ee_ppacw_bits(a, b)
void func_004CC9B4(void *arg0) {
    /* matching device: preserve local storage before the outgoing arguments. */
    u128 slots[2];
    Name name;
    s128 place;
    /* matching device: pin key to its original register. */
    register s32 key asm("s1");
    s32 id;

    if (func_0037052C(D_0073A1A8) & 0xFF) {
        func_001F0268((void *)func_003704E8(D_0073A1A8));
    }
    key = M2C_FIELD(arg0, s32 *, 4);

    name = Octaword_fromText((const char *)&D_006DBE98);
    id = func_001E8BE8(&D_006DBEA0, key, &name);
    {
        /* matching device: keep the store value in t7 until the address is ready. */
        register __typeof__(D_0073A1A8) value asm("t7") = id;

        D_0073A1A8 = value;
    }
    /* matching device: form the low pair in t6 from the bits of 0.1f and 0.75f. */
    register s32 x asm("t6") = 0x3DCCCCCD;
    register s32 y asm("t7") = 0x3F400000;

    s128 xy = EE_ppacw(y, x);

    /* matching device: reuse t7 for the zero lanes. */
    register s32 zero asm("t7") = 0;

    place = EE_ppacw(EE_ppacw(zero, zero), xy);
    func_001E7510((void *)func_003704E8(id), place);
}
