#include "common.h"
#include "m2c_macros.h"

s32 *malloc_alloc_oom_malloc();
s32 *malloc(s32);

/* Makes an empty list of requests for a new camera. */
void CameraRequestList_construct(void ***arg0) {
    void **n;

    n = malloc(0xC);
    if (n == NULL) {
        n = malloc_alloc_oom_malloc(0xC);
    }
    *arg0 = n;
    n[0] = n;
    (*arg0)[1] = *arg0;
}
