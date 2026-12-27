#include "common.h"
#include "name_compare.h"

typedef struct { u128 a, b; } Name;
typedef struct { const char *name; Name *a, *b; } Entry;
extern Entry D_00693D30[];
extern Name D_00741800;
int strcmp(const char *, const char *);

/* Finds the name of the music for an area, calm or alarmed; none if the area is not in the list. */
Name *MGSAlert_findMusic(void *self, const char *key, s32 alternate) {
    s32 i;
    /* matching device: packed name comparison. */
    /* matching device: keep the empty flag separate from the address register. */
    s32 empty = 0;
    __asm__("" : "+r"(empty));
    Name *result = &D_00741800;
    if (emptyName(result->a)) empty = emptyName(result->b) != 0;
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
