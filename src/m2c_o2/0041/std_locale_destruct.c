#include "common.h"

typedef struct Ref {
    s32 count;
} Ref;
s32 std_locale_Impl_destruct(Ref *);
void operator_delete(void *);

/* Drops a locale's reference to its implementation and destroys that implementation when the last owner releases it. */
void std_locale_destruct(Ref **a0) {
    Ref *p = *a0;
    s32 c = p->count;
    p->count = c - 1;
    if (c == 1) {
        std_locale_Impl_destruct(p);
        operator_delete(p);
    }
}
