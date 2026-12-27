#include "common.h"
#include "m2c_macros.h"

s32 SHandle_isAlive();
M2C_UNK vector_pushBack_ConsoleHandle();
extern M2C_UNK **D_0063F8EC;

/* Marks a console for deletion by the next update; a handle whose console is gone already is ignored. */
void scrollConsoles_remove(s32 arg0) {
    s32 sp[4];
    sp[0] = arg0;
    if (SHandle_isAlive(arg0) & 0xFF) {
        vector_pushBack_ConsoleHandle((u8 *)D_0063F8EC + 0x18, sp);
    }
}
