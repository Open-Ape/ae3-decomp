#include "common.h"
#include <string.h>

typedef struct { char *name; int pad[2]; } Entry;

int func_003A78F8(u8 *p, const char *s) {
    int i, offset;
    int count = *(u16 *)(p + 0x14);
    i = 0;
    if (count) {
        offset = 0;
        do {
            if (!strcmp(s, ((Entry *)(offset + *(s32 *)(p + 0x1C)))->name)) return i;
            offset += sizeof(Entry);
        } while (++i < count);
    }
    return -1;
}
