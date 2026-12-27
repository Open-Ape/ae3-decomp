#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
s32 NavTriangle_contains(void *, v4si, f32);

/* Returns the first listed navigation triangle containing the horizontal position, or null if none does. */
void *enemyPoints_findContainingTriangle(void **p, v4si *v)
{
    /* matching device: preserve separate pointer reads. */
    for (;;) {
        if (*(void *volatile *)p == NULL) {
            break;
        }
        void *entry = *(void *volatile *)p;
        v4si vec = *v;
        if ((u8)NavTriangle_contains(entry, vec, 0.0f)) {
            break;
        }
        p++;
    }
    return *p;
}
