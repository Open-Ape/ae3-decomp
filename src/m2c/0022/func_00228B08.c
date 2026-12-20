#include "common.h"

/* Each entry points to a subrange consumed by func_00228A30. */
typedef struct Entry228A30 Entry228A30;
typedef struct {
    s32 unk0;
    Entry228A30 *begin;
    Entry228A30 *end;
    Entry228A30 *capacity;
} List228A30;

typedef struct {
    s32 unk0;
    List228A30 *begin;
    List228A30 *end;
} List228B08;

s32 func_00228A30(List228A30 *entry);

s32 func_00228B08(List228B08 *self)
{
    /* matching device: start the result in v0 and retain the loop index in s0. */
    s32 best;
    register u32 i asm("s0");
    s32 r;
    register s32 init asm("v0") = 0;
    asm("" : "+r"(init));
    best = init;
    i = 0;
    /* matching device: copy the initial result before saving the list in s2. */
    asm("" :: "r"(best));
    register List228B08 *list asm("s2") = self;
    goto test;
    do {
        r = func_00228A30(&list->begin[i]);
        if (r == 3) {
            if (best == 0) {
                best = 3;
            }
        } else if (best < r || best == 3) {
            best = r;
        }
        i++;
    test:
        ;
    } while (i < (u32)(list->end - list->begin));
    return best;
}
