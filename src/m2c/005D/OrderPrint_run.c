#include "common.h"
#include "m2c_macros.h"

void ScrollConsole_print(s32, void *, void *);
s32 scrollConsoles_find();
s32 SHandle_h2p();
extern M2C_UNK D_00717718;
extern M2C_UNK D_00717720;

/* Prints the text of the order for the developers and ends. */
s32 OrderPrint_run(void *arg0) {
    s128 *var_s0;

    var_s0 = (void *)((u8 *)arg0 + 0x50);
    s32 t = SHandle_h2p(scrollConsoles_find(&D_00717718));
    ScrollConsole_print(t, &D_00717720, var_s0);
    return 1;
}
