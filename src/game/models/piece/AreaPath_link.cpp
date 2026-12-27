/*
 * Joins the areas of a path search (area_path.h). It belongs into piece.cpp.
 * matching device: -fforce-addr, because retail keeps the address of the links in a register.
 */
#include "game/models/area_path.h"

/* Joins the entries whose areas are neighbours. */
extern "C" void AreaPath_link(AreaPath *path)
{
    /* matching device: the saved registers s1 and s5. */
    register AreaPath *self asm("s1") = path;
    register s32 i asm("s5");

    for (i = 0; i < self->count; i++) {
        /* matching device: the address of the entries is loaded before the one of the area. */
        register AreaPathEntry *entries asm("t7") = self->entries;
        Area *area = entries[i].area;

        for (s32 exit = 0; exit < NavTriangle_getLinkCount(area); exit++) {
            s32 neighbour = AreaPath_indexOf(self, NavTriangle_getNeighbour(area, exit));
            if (neighbour != -1) {
                self->entries[i].links.entry.value[self->entries[i].links.count] = neighbour;
                self->entries[i].links.kind.value[self->entries[i].links.count] = NavTriangle_getLinkKind(area, exit);
                /* matching device: the offset of the entry is added to the address of the entries, not the other way round. */
                AreaPathEntry *entry = (AreaPathEntry *)((u32)i * sizeof(AreaPathEntry) + (u32)self->entries);
                s32 n = entry->links.count;
                entry->links.count = n + 1;
                entry->links.exit.value[n] = exit;
            }
        }
    }
}
