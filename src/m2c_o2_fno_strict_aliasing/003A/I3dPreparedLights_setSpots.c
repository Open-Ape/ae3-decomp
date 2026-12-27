/* matching device: -O2 -G0 -fno-strict-aliasing preserves the instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"
f32 cosf(f32);
s32 I3dRender_allocateFromTop(void *, s32);
void I3dVector_normalize(f32 *, f32 *);
f32 sinf(f32);

/* Copies the spot lights into the packet memory of the frame, limits their inner and outer angle (radians) and stores
 * the cosines that drawing needs. */
s32 I3dPreparedLights_setSpots(void *arg0, u32 arg1, s32 arg2) {
    f32 limit;
    f32 outerCos;
    f32 inner;
    f32 difference;
    f32 outer;
    s32 offset;
    s32 input;
    s32 buffer;
    u32 source;
    u32 index;
    u32 count;
    void *destination;
    void *object;

    object = arg0;
    source = arg1;
    input = arg2;
    M2C_FIELD(object, u32 *, 0x20) = arg1;
    if (arg1 != 0) {
        /* matching device: prepare the allocation arguments before clearing the loop counter. */
        void *pool = M2C_FIELD(arg0, void **, 0x38);
        u32 bytes = arg1 * 4;
        asm("" : : "r"(pool), "r"(bytes));
        index = 0;
        buffer = I3dRender_allocateFromTop(pool, bytes);
        if (source != 0) {
            count = source;
            do {
                offset = index << 6;
                source = input + offset;
                destination = (void *)(buffer + offset);
                M2C_FIELD(destination, s128 *, 0) = (s128) M2C_FIELD(source, s128 *, 0);
                I3dVector_normalize((f32 *)(destination + 0x10), (f32 *)(source + 0x10));
                M2C_FIELD(destination, s128 *, 0x20) = (s128) M2C_FIELD(source, s128 *, 0x20);
                outer = M2C_FIELD(source, f32 *, 0x34);
                inner = M2C_FIELD(source, f32 *, 0x30);
                if (outer > 1.5697963f) {
                    outer = 1.5697963f;
                }
                if (outer < 0.00100000005f) {
                    outer = 0.00100000005f;
                }
                if (inner > 1.5697963f) {
                    inner = 1.5697963f;
                }
                if (inner < 0.00100000005f) {
                    inner = 0.00100000005f;
                }
                limit = outer * 0.95f;
                if (limit < inner) {
                    inner = limit;
                }
                index += 1;
                difference = cosf(inner);
                outerCos = cosf(outer);
                difference -= outerCos;
                M2C_FIELD(destination, f32 *, 0x30) = outerCos;
                difference = 1.0f / difference;
                M2C_FIELD(destination, f32 *, 0x38) = (f32) (outerCos * outerCos);
                M2C_FIELD(destination, f32 *, 0x34) = difference;
                M2C_FIELD(destination, f32 *, 0x3C) = (f32) (1.0f / sinf(outer));
            } while (index < count);
        }
        M2C_FIELD(object, s32 *, 0x24) = buffer;
    } else {
        M2C_FIELD(arg0, s32 *, 0x24) = 0;
    }
    return 0;
}
