/* Diagnostic draft only. See NOTE.md. */
#include "common.h"

typedef struct {
    u8 pad[0x10];
    u16 flags;
    u8 pad12[0x12];
    f32 *times;
} Table;

s32 func_003ABAA8(void *, u16 *, Table *);
u32 func_003ABE60(u16 *, Table *, void *, s32, f32);

s32 func_003ABF68(u16 *key, void *out, s32 flags, Table *data, f32 time)
{
    f32 weight, start;
    f32 one = 1.0f;
    s32 success = 0;
    if (key && data) {
    /* matching device: constrain the lifetime of one. */
    __asm__("" : "+f"(one));
    start = data->times[key[0]];
    weight = one;
    if (!(time < start)) {
        weight -= (time - start) * data->times[key[1]];
        if (weight < 0.0f)
            weight = 0.0f;
    }
    if (weight == one) {
        func_003ABAA8(out, key, data);
    } else {
        s32 bits = flags & 0x222;
        if (bits && (data->flags & 4))
            flags = (flags & ~0x222) | (bits >> 1);
        func_003ABE60(key, data, out, flags, weight);
    }
        success = 1;
    }
    return success;
}
