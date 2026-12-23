/* matching device: -fno-exceptions -fforce-addr */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>
#include "common.h"

/* Inferred from the point tests, slot flags and copied result. */
struct Name { s128 lo, hi; };
struct Point {
    char name[0x1C];
    s32 condition;
    u8 pad20[4];
    s32 slot;
    s32 index;
};
struct PointGroup {
    s32 owner;
    std::vector<Point> points;
};
struct Choice {
    Name name;
    s32 index;
    s32 owner;
};
struct PointState {
    u8 pad[0x306];
    bool used[1];

    /* matching device: integer addition keeps the index as the first operand. */
    bool &at(s32 index) { return ((PointState *)(index + (s32)this))->used[0]; }
};

extern "C" {
s32 func_002282B4(s32);
s32 func_0036F508(void *, s32, s32);
Name Octaword_fromText(const char *);
extern PointState D_00649910;
extern u8 D_00698E48[];
}

namespace std {
template<> void __simple_alloc<int, __malloc_alloc_template<0> >::deallocate(int *, size_t)
    __asm__("func_0048C270");
template<> void vector<int>::_M_insert_aux(iterator, const int &) __asm__("func_0048C118");
template<> void vector<int>::_M_fill_insert(iterator, size_type, const int &) __asm__("func_004EBE68");
}

enum { SLOT_USED = 1, SLOT_FREE = 2, SLOT_ALLOWED = 4 };

/* Picks a random unused point, from the first slot that has both an allowed and a free point when there is one. */
extern "C" s32 func_00228620(PointGroup *group, Choice *choice)
{
    std::vector<int> candidates;
    std::vector<int> slots;
    PointState *state = &D_00649910;

    candidates.reserve(group->points.size());
    for (size_t i = 0; i < group->points.size(); i++) {
        s32 slot = group->points[i].slot;
        if (slots.size() <= slot)
            slots.resize(slot + 1);
        if (func_002282B4(group->points[i].condition)) {
            slots[slot] |= SLOT_ALLOWED;
            if (state->at(group->points[i].index))
                slots[slot] |= SLOT_USED;
            else
                slots[slot] |= SLOT_FREE;
        }
    }

    s32 selected = -1;
    for (size_t i = 0; i < slots.size(); i++) {
        if (slots[i] == (SLOT_ALLOWED | SLOT_FREE | SLOT_USED) || slots[i] == (SLOT_ALLOWED | SLOT_FREE)) {
            if (selected == -1)
                selected = i;
        }
    }

    for (size_t i = 0; i < group->points.size(); i++) {
        if (!state->at(group->points[i].index) && func_002282B4(group->points[i].condition)
            && (selected == -1 || selected == group->points[i].slot))
            candidates.push_back(i);
    }

    if (candidates.empty())
        return 0;

    s32 pick = candidates[func_0036F508(D_00698E48, 0, candidates.size())];
    state->at(group->points[pick].index) = true;
    choice->name = Octaword_fromText(group->points[pick].name);
    choice->index = group->points[pick].index;
    choice->owner = group->owner;
    return 1;
}
