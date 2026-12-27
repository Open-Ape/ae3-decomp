#include "m2c_ee_packed.h"
#include "name_compare.h"

#include "m2c_macros.h"

M2C_UNK *Placeholder_getLink(void *);
typedef struct { int pad; int count; } List;
typedef struct { void *vt; int id; _Bool found; } Visitor;
extern char enemy_LinkSearch_vtable[], enemy_EnemyPlaceVisitor_vtable[];
extern void *stagePlaceholders;
void PlaceholderTable_visit(void *, Visitor *);
void boss_PlaceVisitor_destruct_base(Visitor *);

/* Counts enemy places with incoming links but no outgoing link when sizing the group list. */
void enemy_LinkEndCounter_take(List *self, int id) {
    s128 *v = (s128 *)Placeholder_getLink((void *)id);
    s32 empty = 0;
    if (emptyName(v[0])) {
        empty = emptyName(v[1]) != 0;
    }
    if ((u8)empty) {
        Visitor v;
        v.id = id;
        v.found = 0;
        v.vt = enemy_LinkSearch_vtable;
        PlaceholderTable_visit(stagePlaceholders, &v);
        if (v.found)
            ++self->count;
        v.vt = enemy_EnemyPlaceVisitor_vtable;
        boss_PlaceVisitor_destruct_base(&v);
    }
}
