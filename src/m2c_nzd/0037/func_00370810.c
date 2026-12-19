/* Returns a bit mask of the list entries named by the three-byte codes in the string. */
#include "common.h"
typedef struct { s32 count; s32 *keys; } KeyList;
u32 strlen(const char *);

u32 func_00370810(KeyList *list, const u8 *s)
{
    s32 n = strlen((const char *)s) / 3;
    u32 mask = 0;
    s32 i, j;
    for (i = 0; i < n; i++) {
        const u8 *p = &s[i * 3];
        s32 b1 = p[1] << 16;
        s32 b2 = p[2] << 8;
        s32 key = (p[0] << 24) + (b2 + b1);
        for (j = 0; j < list->count; j++) {
            if (list->keys[j] == key) {
                mask |= 1 << j;
                break;
            }
        }
    }
    return mask;
}
