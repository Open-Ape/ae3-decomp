/* matching device: -fforce-addr keeps the lookup indexed by the loop counter. */
#include "common.h"
#include <string.h>

typedef struct {
    int count;
    const char *names[1];
} List;

int func_0038FDF4(List *p, const char *s) {
    int i;
    for (i = 0; i < p->count; ++i) {
        if (!strcmp(p->names[i], s))
            return 0;
    }
    int idx = p->count;
    p->count = idx + 1;
    p->names[idx] = s;
    return 1;
}
