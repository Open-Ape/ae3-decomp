#include "common.h"

typedef struct {
    s128 a, b;
} Entry;

Entry *func_00619C04(Entry *p, Entry *end, Entry *dest) {
    for (; p != end; ++p, ++dest)
        if (dest)
            *dest = *p;
    return dest;
}
