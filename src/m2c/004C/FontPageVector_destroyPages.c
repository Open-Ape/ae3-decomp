#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Pair8;

/* Destroys the page records of a font; they are plain numbers, so the loop does nothing. */
void FontPageVector_destroyPages(Pair8 *first, Pair8 *last) {
    for (; first != last; ++first) {
    }
}
