#include "common.h"

void NameMap_destruct();

/* Frees the map that finds a path sequence by its name, when the player leaves the area. */
void ActionSequenceMap_destruct(s32 *arg0) {
    NameMap_destruct(arg0);
    /* matching device: keeps the last call before the epilogue (retail makes no tail call here). */
    __asm__("");
}
