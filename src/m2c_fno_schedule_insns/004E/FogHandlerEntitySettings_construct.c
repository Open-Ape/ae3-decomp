#include "common.h"
#include "m2c_macros.h"
/* Start values for the settings of an object that blends the fog between named settings: empty names, 6 seconds to
 * clear it. */
/* matching device: keep the initialization order with the first scheduling pass disabled. */
void FogHandlerEntitySettings_construct(void *arg0) {
    u32 index;
    void *entry;
    s32 remaining = 15;
    /* matching device: retain the two stack stores for the empty name. */
    s128 slots[2];

    /* matching device: preserve the empty constructor loop for all 16 entries. */
    do {
        remaining--;
    } while (remaining != -1);
    slots[0] = 0;
    slots[1] = 0;
    u32 limit = 16;
    index = 0;

    entry = arg0;
    M2C_FIELD(arg0, s128 *, 0) = 0;
    /* matching device: separate the first name store from subsequent clears. */
    __asm__ volatile("" : : : "memory");
    M2C_FIELD(arg0, s128 *, 0x10) = 0;
    M2C_FIELD(arg0, s128 *, 0x260) = 0;
    M2C_FIELD(arg0, s128 *, 0x270) = 0;
    M2C_FIELD(arg0, s128 *, 0x220) = 0;
    M2C_FIELD(arg0, s128 *, 0x230) = 0;
    do {
        M2C_FIELD(entry, s128 *, 0x20) = 0;
        index += 1;
        M2C_FIELD(entry, s128 *, 0x30) = 0;
        entry += 0x20;
    } while (index < limit);
    M2C_FIELD(arg0, s128 *, 0x2A0) = 0;
    M2C_FIELD(arg0, s128 *, 0x2B0) = 0;
    M2C_FIELD(arg0, f32 *, 0x2C0) = 6.0f;
    M2C_FIELD(arg0, s128 *, 0x280) = 0;
    M2C_FIELD(arg0, s128 *, 0x290) = 0;
    M2C_FIELD(arg0, s128 *, 0x240) = 0;
    M2C_FIELD(arg0, s128 *, 0x250) = 0;
}
