#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: use the VU0 constant vector as the initial value. */
register v4sf origin asm("vf0");

typedef struct { v4sf *begin, *end, *capacity; } Vector;
#ifdef VERSION_SCPS_15096
typedef struct { u8 pad[0xD4]; Vector values; } Object;
#else
typedef struct { u8 pad[0xB4]; Vector values; } Object;
#endif

void func_004630C8(Vector *, v4sf *, v4sf *);

void func_001E3518(Object *self, u32 index, v4sf value)
{
    for (;;) {
        Vector *vec = &self->values;
        v4sf *end = self->values.end;
        v4sf *begin = self->values.begin;
        if (index < (u32)(end - begin)) {
            /* matching device: keep the base separate from the scaled index. */
            asm("" : "+r"(begin));
            *(v4sf *)((u8 *)begin + (index << 4)) = value;
            return;
        }

        v4sf initial;
        /* matching device: store the default element in the capacity test slot. */
        asm("sqc2 %1,%0" : "=m"(initial) : "j"(origin));
        if (end != self->values.capacity) {
            if (end)
                *end = origin;
            self->values.end = end + 1;
        } else {
            func_004630C8(vec, end, &initial);
        }
    }
}
