#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(void *);
void vector_destruct_base_ConsoleHandle(void *);
void vector_destruct_ConsoleHandle(void *);
M2C_UNK vector_destroyRange_ConsoleHandle(s32, s32, M2C_UNK);
extern void *D_0063F8EC;

/* Frees the lists of the scroll consoles when the text system ends; the consoles themselves are not deleted here. */
void scrollConsoles_destroy(void) {
    void *temp_s0;

    temp_s0 = D_0063F8EC;
    if (temp_s0 != NULL) {
        vector_destruct_ConsoleHandle(temp_s0 + 0x18);
        vector_destruct_ConsoleHandle(temp_s0 + 0xC);
        vector_destroyRange_ConsoleHandle(M2C_FIELD(temp_s0, s32 *, 0), M2C_FIELD(temp_s0, s32 *, 4), 0);
        vector_destruct_base_ConsoleHandle(temp_s0);
        operator_delete(temp_s0);
    }
}
