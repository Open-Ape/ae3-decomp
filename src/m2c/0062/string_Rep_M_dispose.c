#include "common.h"

void string_Rep_M_destroy(void *);

typedef struct { s32 a; s32 b; s32 c; } S626D48;
/* Drops one reference to the character storage and frees it when the last string releases it. */
void string_Rep_M_dispose(S626D48 *arg0, void *allocator) {
    s32 old = arg0->c;
    arg0->c = old - 1;
    if (old <= 0) {
        string_Rep_M_destroy(arg0);
    }
}
