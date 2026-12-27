#include "common.h"

s32 sh_isValid(s32);

/* Frees the memory block of a handle, or does nothing if the handle is no longer valid; no caller is known. */
void sh_freeIfValid(s32 arg0) {
    Sg2Mem_checkInit();
    if (sh_isValid(arg0) != 0) {
        sh_free(arg0);
    }
}
