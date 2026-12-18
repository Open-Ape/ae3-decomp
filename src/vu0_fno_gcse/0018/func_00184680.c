/* matching device: -Os -G0 -mvu0-use-vf1-vf31 -fno-gcse for this instruction order. */
#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));

/* Callback signatures and threshold entries are inferred from the virtual calls and eight-byte stride. */
typedef f32 (*Measure)(void *, void *, v4sf *);
typedef void (*Notify)(void *, void *, s32);
typedef struct { f32 limit; u8 active; u8 pad[3]; } Threshold;

void func_00184680(void *self) {
    /* The third argument points to the displacement between the endpoints. */
    v4sf delta;
    Notify **onEnable;
    Notify **onDisable;
    Measure **metric;
    f32 value;
    u32 base;
    u32 offset;
    s32 count;
    s32 enabled;
    s32 i;
    s32 disabled;
    s8 active;
    Threshold *entry;

    /* matching device: read the second endpoint first, followed by the first endpoint. */
    volatile v4sf *p = (volatile v4sf *)self;
    v4sf x, y;
    asm("lqc2 %0,%1" : "=j"(x) : "m"(p[1]));
    /* matching device: keep both endpoint loads in VU0 registers. */
    asm("lqc2 %0,%1" : "=j"(y) : "m"(p[0]));
    /* matching device: issue the receiver load before the vector subtraction. */
    metric = M2C_FIELD(self, Measure **volatile *, 0x30);
    v4sf d = __builtin_mips5900_vsub(15, x, y, x);
    Measure *table = *metric;
    delta = d;
    disabled = 0;

    value = (*table)(metric, self, &delta);
    M2C_FIELD(self, s32 *, 0x28) = 0;
    count = M2C_FIELD(self, s32 *, 0x24);
    enabled = 0;
    if (count > 0) {
        /* matching device: start the scan in t3, separately from the two bitmasks. */
        register s32 first asm("t3") = 0;
        asm("" : "+r"(first));
        i = first;
        do {
            base = M2C_FIELD(self, s32 *, 0x20);
            offset = i * 8;
            entry = (void *)(offset + base);
            active = 1;
            if (!(value < entry->limit)) {
                active = 0;
                /* matching device: materialize the failed comparison before testing the flag. */
                __asm__ volatile("" : : "r"(active));
            }
            if (active != 0) {
                M2C_FIELD(self, u32 *, 0x28) |= 1u << i;
            }
            if (entry->active != active) {
                if (active != 0) {
                    enabled |= 1u << i;
                } else {
                    disabled |= 1u << i;
                }
                M2C_FIELD((offset + base), s8 *, 4) = active;
            }
            i += 1;
        } while (i < count);
    }
    if (enabled != 0) {
        onEnable = M2C_FIELD(self, Notify ***, 0x2C);
        (**onEnable)(onEnable, self, enabled);
    }
    if (disabled != 0) {
        onDisable = M2C_FIELD(self, Notify ***, 0x2C);
        (*onDisable)[1](onDisable, self, disabled);
    }
}
