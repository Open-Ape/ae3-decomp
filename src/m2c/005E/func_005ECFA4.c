#include "common.h"
#include "m2c_macros.h"

typedef struct Key Key;
typedef struct Entry {
    void *vtable;
} Entry;

Entry *entities_find_0020B130(const Key *);
extern s128 D_007199D0;

/* matching device: use the EE maximum instruction for a single-precision clamp. */
static inline f32 Max(f32 a, f32 b)
{
    f32 r;
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

void func_005ECFA4(void *self)
{
    f32 step;
    f32 pos;
    f32 limit;
    u8 active;
    Entry *entry;

    if (M2C_FIELD(self, u8 *, 0xC04)) {
        step = M2C_FIELD(self, f32 *, 0x1B0) * M2C_FIELD(self, f32 *, 0xBF8);
    } else {
        step = M2C_FIELD(self, f32 *, 0x1B0);
    }
    entry = entities_find_0020B130((const Key *)((u8 *)self + 0x150));
    if (entry) {
        void *item = M2C_FIELD(entry->vtable, void *(**)(Entry *, s128), 8)(entry, D_007199D0);
        if (item) {
            __asm__ volatile(""); /* matching device: preserve the null-test branch direction. */
            active = M2C_FIELD(item, u8 *, 4);
        } else {
            active = 0;
        }
    } else {
        active = 0;
    }
    if (active) {
        step = Max(step, 0.026f);
    }

    pos = M2C_FIELD(self, f32 *, 0x1AC) + step;
    M2C_FIELD(self, f32 *, 0x1AC) = pos;
    if (pos < 0.0f) {
        M2C_FIELD(self, f32 *, 0x1AC) = pos + M2C_FIELD(self, f32 *, 0x280);
    }
    pos = M2C_FIELD(self, f32 *, 0x1AC);
    limit = M2C_FIELD(self, f32 *, 0x280);
    if (limit < pos) {
        M2C_FIELD(self, f32 *, 0x1AC) = pos - limit;
    }
}
