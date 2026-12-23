#include "common.h"

typedef struct PtrArray {
    s32 unk0;
    u32 count;
    void *data[1];
} PtrArray;

typedef s32 (*CmpFunc)(void *, void *, void *);

#define SIFT_DOWN(k, n)                                                                                    \
    while (2 * k + 1 < n) {                                                                                \
        if (2 * k + 2 < n && cmp(ctx, e[2 * k + 2], e[2 * k + 1]) > 0 && cmp(ctx, e[2 * k + 2], e[k]) > 0) { \
            void *t = e[k];                                                                                 \
            e[k] = e[2 * k + 2];                                                                           \
            e[2 * k + 2] = t;                                                                              \
            k = 2 * k + 2;                                                                                 \
        } else if (cmp(ctx, e[2 * k + 1], e[k]) > 0) {                                                     \
            void *t = e[k];                                                                                 \
            e[k] = e[2 * k + 1];                                                                           \
            e[2 * k + 1] = t;                                                                              \
            k = 2 * k + 1;                                                                                 \
        } else {                                                                                           \
            break;                                                                                         \
        }                                                                                                  \
    }

void frame_heapsort(void *ctx, CmpFunc cmp, PtrArray *arr) {
    void **e = arr->data;
    u32 n = arr->count;
    u32 i;
    u32 k;
    void *tmp;

    for (i = n; i != 0;) {
        k = --i;
        SIFT_DOWN(k, n)
    }
    while (n >= 2) {
        n--;
        tmp = e[0];
        e[0] = e[n];
        e[n] = tmp;
        k = 0;
        SIFT_DOWN(k, n)
    }
}
