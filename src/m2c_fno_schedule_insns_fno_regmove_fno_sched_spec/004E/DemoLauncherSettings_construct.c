#include "common.h"
#include "m2c_macros.h"
/* Start values for the settings of a demo launcher: empty names, half a second of blend, music suppressed, no list
 * entries. */
/* matching device: preserve the loop schedule and register moves. */
void DemoLauncherSettings_construct(void *arg0) {
    u32 index;
    void *entry;
    s32 remaining = 15;
    /* matching device: reserve the temporary name slot in this frame. */
    s128 slots[2];

    /* matching device: keep the empty constructor loop for all 16 entries. */
    do {
        remaining--;
    } while (remaining != -1);
    /* matching device: complete array construction before clearing the fields. */
    __asm__ volatile("" : : : "memory");
    M2C_FIELD(arg0, s32 *, 0xE4) = 0;
    M2C_FIELD(arg0, _Bool *, 0xE0) = 1;
    index = 0;
    /* matching device: initialize the index before loading the comparison limit. */
    asm("" : "+r"(index));
    /* matching device: keep the limit in t4 for the unsigned comparison. */
    register u32 limit asm("t4") = 16;
    asm("" : "+r"(limit));

    entry = arg0;
    M2C_FIELD(arg0, s128 *, 0x300) = 0;
    M2C_FIELD(arg0, s32 *, 0xE8) = 0x10;
    M2C_FIELD(arg0, s128 *, 0x310) = 0;
    do {
        M2C_FIELD(entry, s128 *, 0xF0) = 0;
        index += 1;
        M2C_FIELD(entry, s128 *, 0x100) = 0;
        entry += 0x20;
    } while (index < limit);
    M2C_FIELD(arg0, _Bool *, 0x322) = 0;
    M2C_FIELD(arg0, _Bool *, 0x2F8) = 0;
    M2C_FIELD(arg0, _Bool *, 0x321) = 0;
    M2C_FIELD(arg0, f32 *, 0x2F0) = 0.5f;
    M2C_FIELD(arg0, _Bool *, 0x320) = 1;
    M2C_FIELD(arg0, f32 *, 0x2F4) = 0.5f;
    M2C_FIELD(arg0, s128 *, 0xC0) = 0;
    M2C_FIELD(arg0, s128 *, 0xD0) = 0;
    M2C_FIELD(arg0, s128 *, 0xA0) = 0;
    M2C_FIELD(arg0, s128 *, 0xB0) = 0;
    M2C_FIELD(arg0, s128 *, 0x80) = 0;
    M2C_FIELD(arg0, s128 *, 0x90) = 0;
}
