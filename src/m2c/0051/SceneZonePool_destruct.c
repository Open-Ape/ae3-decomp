#include "common.h"

void MemoryPool_destruct();

/* Frees the pool from which the zones of a scene are taken. */
void SceneZonePool_destruct(void *arg0) {
    MemoryPool_destruct(arg0);
    /* matching device: keeps the last call before the epilogue (retail makes no tail call here). */
    __asm__("");
}
