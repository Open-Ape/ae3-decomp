#include "common.h"
#include "m2c_macros.h"

void *entities_find_0020B130(const void *);
void Octaword_fromText(void *, const char *);
void func_005CDDF8(void *, void *const *);
int sprintf(char *, const char *, ...);
extern const char D_007172A8[];

void func_005CD880(void *arg0) {
    u8 sp[0x50] __attribute__((aligned(16)));
    u8 *name;
    s32 number;
    u32 index;
    void *entry;
    void *self;

    number = 0;
    self = arg0;
    do {
        sprintf((char *)sp, D_007172A8, number);
        name = (sp + 0x20);
        Octaword_fromText(name, (char *)sp);
        number += 1;
        entry = entities_find_0020B130(name);
        M2C_FIELD(sp, void **, 0x40) = entry;
        if (entry != NULL) {
            func_005CDDF8(self + 0x2D8, (void **)(sp + 0x40));
        }
        index = 0;
    } while (number < 0xFF);

    /* matching device: entering at the test keeps the increment on the taken branch. */
    goto test;
again:
    ++index;
test:
    if (index < (u32) ((s32) (M2C_FIELD(self, s32 *, 0x2DC) - M2C_FIELD(self, s32 *, 0x2D8)) >> 2))
        goto again;
    /* matching device: preserve the final index on loop exit. */
    __asm__ volatile("" : : "r"(index));
}
