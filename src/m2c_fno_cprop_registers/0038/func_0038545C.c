/* matching device: -fno-cprop-registers preserves the separate source and destination moves. */
#include "common.h"
#include "m2c_macros.h"

typedef struct { u128 a, b; } Name;

void *func_006175C4(void *);
Name Octaword_fromText(const char *);
void func_00371424(s32 *, s32, s32);
extern void *D_00699A0C;

void func_0038545C(const char *text, s32 flag)
{
    /* matching device: spill the low byte before the table lookup. */
    volatile u8 mode = flag;
    Name name;
    Name *key = &name;
    s32 *table = func_006175C4(M2C_FIELD(D_00699A0C, void **, 4));
    s32 bits;

    /* matching device: move the text to a1 before setting up the return buffer in a0. */
    register const char *src asm("a1");
    asm("move %0,%1" : "=r"(src) : "r"(text), "r"(table));
    asm("" : "+r"(key) : "r"(src));
    *key = Octaword_fromText(src);
    /* matching device: load a full register so the mask fits in the call delay slot. */
    asm("lbu %0,%1" : "=r"(bits) : "m"(mode));
    func_00371424(table, (s32)key, bits & 1);
}
