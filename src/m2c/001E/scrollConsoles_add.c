#include "common.h"
#include "m2c_macros.h"

void ScrollConsole_construct(void *, s32);
s32 SHandle_create(void *);
void *operator_new(s32);
M2C_UNK vector_pushBack_ConsoleHandle();
extern M2C_UNK **D_0063F8EC;

/* Creates a console from its settings and returns its handle; it becomes active with the next update. */
s32 scrollConsoles_add(s32 arg0) {
    s32 sp0;
    void *p;

    p = operator_new(0x60);
    ScrollConsole_construct(p, arg0);
    sp0 = SHandle_create(p);
    vector_pushBack_ConsoleHandle((u8 *)D_0063F8EC + 0xC, &sp0);
    return sp0;
}
