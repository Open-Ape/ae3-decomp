/*
 * std::list::remove for the names of the boss objects: an inline function of the C++ library that belongs to debug_menu.cpp.
 * matching device: it stands apart because it matches only with -fno-strict-aliasing (build.flags).
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/debug_targets.h"

static inline boss_DebugTargetIterator erase(boss_DebugTargetIterator place)
{
    boss_DebugTargetNode *node = place.node;
    boss_DebugTargetNode *next = node->next;
    boss_DebugTargetNode *previous = node->previous;
    previous->next = next;
    next->previous = previous;
    boss_DebugTargetList_freeNode(node, 1);
    return boss_DebugTargetIterator(next);
}

/* Removes all entries with this name. */
extern "C" void boss_DebugTargetList_remove(boss_DebugTargetList *self, const simd::Octaword &name)
{
    boss_DebugTargetIterator it(self->head->next);
    boss_DebugTargetIterator end(self->head);
    while (it.node != end.node) {
        boss_DebugTargetIterator next = it;
        ++next;
        if (it.node->isCalled(name))
            erase(it);
        it = next;
    }
}
