#include "m2c_ee_packed.h"
#include "name_compare.h"

#include "m2c_macros.h"

M2C_UNK *Placeholder_getLink(void *);
typedef struct { int pad; int *ids; int count; } List;

/* Adds enemy places with outgoing links to the list used to build groups. */
void enemy_LinkedPlaceCollector_take(List *self, int id) {
    s128 *v = (s128 *)Placeholder_getLink((void *)id);
    s32 empty = 0;
    if (emptyName(v[0])) {
        empty = emptyName(v[1]) != 0;
    }
    if (!(u8)empty)
        self->ids[self->count++] = id;
}
