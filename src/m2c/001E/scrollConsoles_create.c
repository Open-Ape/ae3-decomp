#include "common.h"
#include "m2c_macros.h"

M2C_UNK scrollConsoles_addDefaults();
M2C_UNK **operator_new();
void vector_construct_ConsoleHandle(void *, void *);
void allocator_destruct_ConsoleHandle(void *);
extern M2C_UNK **D_0063F8EC;

/* Creates the list of scroll consoles and the four usual ones: default, lua, trap and sound. Called once when the text
 * system starts. */
void scrollConsoles_create(void) {
    u8 sp[0x10];
    M2C_UNK **temp_v0;

    temp_v0 = operator_new(0x24);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = NULL;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    vector_construct_ConsoleHandle((u8 *)temp_v0 + 0xC, sp);
    allocator_destruct_ConsoleHandle(sp);
    vector_construct_ConsoleHandle((u8 *)temp_v0 + 0x18, sp);
    allocator_destruct_ConsoleHandle(sp);
    D_0063F8EC = temp_v0;
    scrollConsoles_addDefaults();
}
