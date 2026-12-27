// std::__median<Obj *, Comp> (GCC 3.2 libstdc++), used by the introsort at sortSpuRegions_introsort;
// Comp orders Obj pointers by the u32 key at offset 4 (same comparator as sortSpuRegions_sortHeap).
#include "common.h"

struct Obj {
    s32 pad;
    u32 key;
};
struct Comp {
    bool operator()(const Obj *a, const Obj *b) const { return a->key < b->key; }
};

extern "C" Obj *const &sortSpuRegions_median(Obj *const &__a, Obj *const &__b, Obj *const &__c, Comp __comp) {
    if (__comp(__a, __b))
        if (__comp(__b, __c))
            return __b;
        else if (__comp(__a, __c))
            return __c;
        else
            return __a;
    else if (__comp(__a, __c))
        return __a;
    else if (__comp(__b, __c))
        return __c;
    else
        return __b;
}
