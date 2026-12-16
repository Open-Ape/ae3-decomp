#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
s32 func_0021B788(void *, v4si, f32);

void *func_0018B2C4(void **p, v4si *v)
{
    /* matching device: preserve separate pointer reads. */
    for (;;) {
        if (*(void *volatile *)p == NULL) {
            break;
        }
        void *entry = *(void *volatile *)p;
        v4si vec = *v;
        if ((u8)func_0021B788(entry, vec, 0.0f)) {
            break;
        }
        p++;
    }
    return *p;
}
