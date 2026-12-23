/* matching device: -fno-schedule-insns preserves the null checks and packed result. */
#include "m2c_ee_packed.h"
#include "m2c_macros.h"

typedef struct Key Key;
typedef struct Entry Entry;
Entry *entities_find_0020B150(const Key *);
f32 Timer_get(f32 *);
void Timer_advance(f32 *, f32);
extern s128 D_0071B200;

/* matching device: use the EE minimum for the upper limit. */
static inline f32 Minimum(f32 a, f32 b)
{
    f32 result;
    __asm__("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

void State_expand_onUpdate(u8 *self)
{
    u8 enabled;
    u8 *owner = M2C_FIELD(self, u8 **, 0x14);
    Entry *entry = entities_find_0020B150((const Key *)(owner + 0x180));
    if (entry != NULL) {
        void *table = M2C_FIELD(entry, void **, 0);
        void *result = M2C_FIELD(table, void *(**)(Entry *, s128), 8)(entry, D_0071B200);
        if (result != NULL) {
            enabled = M2C_FIELD(result, u8 *, 4);
            /* matching device: keep the byte load on the non-null path. */
            __asm__ volatile("" : : "r"(enabled));
        } else {
            enabled = 0;
        }
    } else {
        enabled = 0;
    }
    if (enabled) {
        f32 *timer = (f32 *)(self + 0x40);
        Timer_advance(timer, 1.0f);
        f32 value = Minimum(Timer_get(timer) * 0.2f, 1.0f);
        /* matching device: keep the clamped value in the FPU until packing. */
        __asm__("" : "+f"(value));
        u8 *destination = M2C_FIELD(self, u8 **, 0x14);
        /* matching device: pack the four scalar bit patterns without conversion. */
        M2C_FIELD(destination, s128 *, 0x7C0) = m2c_ee_vec4_bits(value, value, value, 1.0f);
    }
}
