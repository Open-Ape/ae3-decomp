#include "common.h"

typedef struct {
    s32 pad;
    u8 count;
    u8 rest[11];
    char names[][0xB8];
} Table;

#include <string.h>

s32 func_0038E408(Table **self, const char *name)
{
    s32 i;
    const char *p = (*self)->names[0];
    for (i = 0; i < (*self)->count; i++, p += 0xB8) {
        if (strncmp(p, name, strlen(p)) == 0 && strlen(p) == strlen(name))
            return i;
    }
    return -1;
}
