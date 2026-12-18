#include "common.h"
#include "mmi.h"

typedef struct { u128 a, b; } Name;
typedef struct { const char *name; Name *a, *b; } Entry;
extern Entry D_00693D30[];
extern Name D_00741800;
int strcmp(const char *, const char *);

Name *func_005535B4(void *self, const char *key, s32 alternate) {
    s32 i;
    /* matching device: packed name comparison. */
    /* matching device: keep the empty flag separate from the address register. */
    s32 empty = 0;
    __asm__("" : "+r"(empty));
    Name *result = &D_00741800;
    if (EQ128_ZERO(result->a)) empty = EQ128_ZERO(result->b) != 0;
    if ((u8)empty) {
        for (i = 0; i < 10; i++) {
            if (strcmp(D_00693D30[i].name, key) == 0) break;
        }
        result = 0;
        if (i != 10) {
            if (!alternate) result = D_00693D30[i].a;
            else result = D_00693D30[i].b;
        }
    }
    return result;
}
