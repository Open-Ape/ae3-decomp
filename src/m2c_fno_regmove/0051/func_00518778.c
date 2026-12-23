/* matching device: -fno-regmove preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, const void *);
s32 func_003713F8(void *, const void *);
int snprintf(char *, unsigned int, const char *, ...);
extern s32 D_00691FD8;
extern s32 D_00691FDC;
extern char D_006ED5E8[];

void *func_00518778(void *arg0, s32 arg1) {
    u8 sp[0x40] __attribute__((aligned(16)));
    s32 var_s2;

    var_s2 = 0;
    if (D_00691FDC > 0) {
loop_2:
        snprintf((char *)sp, 0x20, D_006ED5E8, D_00691FD8 + (var_s2 << 6));
        Octaword_fromText((sp + 0x20), sp);
        var_s2 += 1;
        /* matching device: preserve argument preparation order. */
        register void *table asm("a0") = (void *)arg1;
        void *key = sp + 0x20;
        __asm__("" : "+r"(key));
        if (func_003713F8(table, key) & 0xFF) {
            typedef struct { s128 a, b; } Name;
            *(Name *)arg0 = *(Name *)(sp + 0x20);
        } else {
            if (var_s2 >= D_00691FDC) {
                goto block_6;
            }
            goto loop_2;
        }
    } else {
block_6:
        M2C_FIELD(arg0, s128 *, 0) = 0;
        M2C_FIELD(arg0, s128 *, 0x10) = 0;
    }
    return arg0;
}
