#include "common.h"

void NameMap_destruct();

/* Frees a list of loaded settings tables by file name; called for the list of the stage when the program ends. */
void ExdbTableMap_destruct(s32 *arg0) {
    NameMap_destruct(arg0);
    /* matching device: keeps the last call before the epilogue (retail makes no tail call here). */
    __asm__("");
}
