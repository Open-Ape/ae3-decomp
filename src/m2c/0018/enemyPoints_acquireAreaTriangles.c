#include "common.h"

/* Layout inferred from the twelve-byte entries and the two passes over the list. */
typedef struct {
    s32 *items;
    s32 refs;
    s32 unknown;
} Slot;

typedef struct {
    u8 pad[0x1024];
    Slot slots[64];
    s32 used;
} Cache;

typedef struct {
    u8 pad[0x14];
    s32 count;
} List;

extern Cache D_0063DD10;
extern List *navGraph_enemies;
extern s32 *_Znaj(u32);
extern const char *NavTriangle_getAreaName(s32);
extern s32 NavGraph_getTriangle(void *, u32);
extern int strcmp(const char *, const char *);

/* Reuses or builds a null-terminated list of navigation triangles for an area, writing the count only for a new list
 * and returning null if full. */
s32 *enemyPoints_acquireAreaTriangles(const char *name, s32 *count)
{
    s32 i, j, k, n;
    List *list;

    for (i = 0; i < 64; ++i) {
        s32 *items = D_0063DD10.slots[i].items;
        if (items && strcmp(NavTriangle_getAreaName(items[0]), name) == 0) {
            ++D_0063DD10.slots[i].refs;
            return items;
        }
    }
    if (D_0063DD10.used >= 64)
        return NULL;

    *count = 0;
    list = navGraph_enemies;
    for (j = 0; j < list->count; ++j) {
        const char *key = NavTriangle_getAreaName(NavGraph_getTriangle(list, j));
        if (key && strcmp(key, name) == 0)
            ++*count;
    }

    for (k = 0; k < 64; ++k) {
        if (!D_0063DD10.slots[k].items) {
            s32 *items;
            ++D_0063DD10.used;
            items = _Znaj((*count + 1) * sizeof(s32));
            D_0063DD10.slots[k].items = items;
            D_0063DD10.slots[k].refs = 1;
            *count = 0;
            for (n = 0; n < list->count; ++n) {
                const char *key = NavTriangle_getAreaName(NavGraph_getTriangle(list, n));
                if (key && strcmp(key, name) == 0)
                    items[(*count)++] = NavGraph_getTriangle(list, n);
            }
            items[*count] = 0;
            return items;
        }
    }
    return NULL;
}
