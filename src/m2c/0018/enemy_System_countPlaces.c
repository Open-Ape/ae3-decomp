#include "common.h"

typedef struct { void *table; s128 key; int result; } Query;
extern void *stagePlaceholders;
extern u8 enemy_PlaceCounter_vtable[], enemy_PlaceVisitor_vtable[];
void PlaceholderTable_visit(void *, Query *);
void boss_PlaceVisitor_destruct_base(char *);

/* Counts available stage places matching a name pattern so callers can size their lists. */
int enemy_System_countPlaces(const s128 *key)
{
    Query q;
    q.table = enemy_PlaceCounter_vtable;
    q.key = *key;
    q.result = 0;
    PlaceholderTable_visit(stagePlaceholders, &q);
    int result = q.result;
    q.table = enemy_PlaceVisitor_vtable;
    boss_PlaceVisitor_destruct_base((char *)&q);
    return result;
}
