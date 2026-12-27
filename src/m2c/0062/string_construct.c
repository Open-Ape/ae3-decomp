#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    s32 count;
    s32 d;
} D772900;

extern D772900 D_00772900;
s32 string_Alloc_hider_construct(void *, void *, void *);

/* Constructs an empty string that shares the one common empty text. */
void string_construct(void *arg) {
    u8 buf[16];
    D_00772900.count++;
    string_Alloc_hider_construct(arg, &D_00772900.d, buf);
}
