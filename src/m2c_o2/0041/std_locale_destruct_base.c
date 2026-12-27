#include "common.h"

typedef struct Ref {
    s32 count;
} Ref;
s32 std_locale_Impl_destruct(Ref *);
void operator_delete(void *);




/* Gives up a reference to the shared data of a locale and frees them with the last one; copy for derived classes. */
void std_locale_destruct_base(Ref **a0) {
    Ref *p = *a0;
    s32 c = p->count;
    p->count = c - 1;
    if (c == 1) {
        std_locale_Impl_destruct(p);
        operator_delete(p);
    }
}
