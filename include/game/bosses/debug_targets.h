#ifndef GAME_BOSSES_DEBUG_TARGETS_H
#define GAME_BOSSES_DEBUG_TARGETS_H

/* The list of the names of all boss objects, for the first debug menu. */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/entity.h"
#include "mmi.h"

/* A std::list<simd::Octaword> of the C++ library: the names of all boss objects. */
struct boss_DebugTargetNode {
    boss_DebugTargetNode *next, *previous;
    simd::Octaword name;    /* 0x10 */

    bool isCalled(const simd::Octaword &other) const { return EQ128(name.lo, other.lo) && EQ128(name.hi, other.hi); }
};

struct boss_DebugTargetIterator {
    boss_DebugTargetNode *node;
    boss_DebugTargetIterator() {}
    boss_DebugTargetIterator(boss_DebugTargetNode *n) : node(n) {}
    boss_DebugTargetIterator(const boss_DebugTargetIterator &other) : node(other.node) {}
    boss_DebugTargetIterator &operator++() { node = node->next; return *this; }
    boss_DebugTargetIterator operator++(int) { boss_DebugTargetIterator before = *this; node = node->next; return before; }
};

struct boss_DebugTargetList {
    boss_DebugTargetNode *head;
    boss_DebugTargetIterator begin() { return boss_DebugTargetIterator(head->next); }
    boss_DebugTargetIterator end() { return boss_DebugTargetIterator(head); }
};

extern "C" void boss_DebugTargetList_freeNode(boss_DebugTargetNode *node, s32 count);

#endif
