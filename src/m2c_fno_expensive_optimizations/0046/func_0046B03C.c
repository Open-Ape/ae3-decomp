/* matching device: -fno-expensive-optimizations preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

void * entities_find_0020B130();
void Octaword_fromText(void *, const void *);
int sprintf(char *, const char *, ...);
extern M2C_UNK D_006BE248;
extern M2C_UNK D_006BE258;

s128 *func_0046B03C(s128 *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    s32 var_s2;

    var_s2 = 0;
loop_1:
    sprintf((char *)sp, (const char *)&D_006BE248, var_s2);
    /* matching device: preserve argument preparation order. */
    void *name = sp + 0x20;
    register void *text asm("a1") = sp;
    Octaword_fromText(name, text);
    var_s2 += 1;
    if (entities_find_0020B130((sp + 0x20)) == 0) {
        M2C_FIELD(arg0, s128 *, 0) = M2C_FIELD(sp, s128 *, 0x20);
        M2C_FIELD(arg0, s128 *, 0x10) = M2C_FIELD(sp, s128 *, 0x30);
    } else if (var_s2 >= 0x64) {
        Octaword_fromText(arg0, &D_006BE258);
    } else {
        goto loop_1;
    }
    return arg0;
}
