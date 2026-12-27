#include "common.h"
#include "name_compare.h"

/* List and result fields inferred from the virtual test and the removal loop. */
typedef struct {
    s128 a, b;
    f32 value;
} Result;

typedef struct List List;
struct List {
    struct {
        void *pad[2];
        s32 (*test)(List *, void **, s128 *, Result *);
    } *vt;
    u8 **items;
    s32 count;
};

void AimList_onSearch(List *, s128 *);
void **AimTarget_getEntity(void *);
void AimList_remove(void **, s32);

/* Retests existing targets with any supplied changes to the search cone and either removes rejected targets or gives
 * them a zero rating. */
void AimList_updateRatings(List *self, s128 first, s128 second, u8 remove)
{
    s32 i = 0;
    while (i < self->count) {
        u8 *item = self->items[i];
        s128 *pair = (s128 *)(item + 0x30);
        if (!sameNameAsm2(first, 0))
            pair[0] = first;
        if (!sameNameAsm2(second, 0))
            *(s128 *)(item + 0x40) = second;
        AimList_onSearch(self, pair);
        void **p = AimTarget_getEntity(item);
        Result result;
        s32 hit = p ? self->vt->test(self, p, pair, &result) : 0;
        if ((u8)hit) {
            *(f32 *)(item + 0x68) = result.value;
        } else {
            *(s32 *)(item + 0x68) = 0;
            if (remove) {
                AimList_remove((void **)self, i);
                continue;
            }
        }
        i++;
    }
}
