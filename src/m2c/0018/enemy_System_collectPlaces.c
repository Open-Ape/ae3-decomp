#include "common.h"

typedef struct { void *vt; u8 pad[0xC]; u128 q; s32 a; s32 r; } L;
extern char enemy_PlaceCollector_vtable[], enemy_PlaceVisitor_vtable[];
extern s32 stagePlaceholders;
void PlaceholderTable_visit(s32, L *);
void enemy_PlaceCollector_sortByHexSuffix(L *);
void boss_PlaceVisitor_destruct_base(L *);

/* Collects available stage places matching the pattern, optionally orders them by hexadecimal suffix and returns the
 * count. */
s32 enemy_System_collectPlaces(u128 *key, s32 a, u8 flag) {
    L l;
    s32 r;
    l.a = a;
    l.vt = enemy_PlaceCollector_vtable;
    l.q = *key;
    l.r = 0;
    PlaceholderTable_visit(stagePlaceholders, &l);
    if (flag) enemy_PlaceCollector_sortByHexSuffix(&l);
    r = l.r;
    l.vt = enemy_PlaceVisitor_vtable;
    boss_PlaceVisitor_destruct_base(&l);
    return r;
}
