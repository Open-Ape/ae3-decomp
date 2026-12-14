#include "common.h"

#include <string.h>
typedef struct { const char *s; int value; } Entry;
int func_004FDD54(Entry **p, const char *s) {
    Entry *it = *p;
    for (; it->s; ++it) {
        if (!strcmp(it->s, s)) return it->value;
    }
    return 0;
}
