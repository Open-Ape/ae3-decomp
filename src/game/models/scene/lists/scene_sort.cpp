/*
 * The parts of std::sort for the models of a scene, as the compiler made them for the order DrawnFirst. sortModels in
 * scene.cpp starts it. Models with a greater order come first; of two with the same order the one with the higher address.
 */

#include "game/models/scene_model.h"

typedef Model *ModelPointer;

static inline bool operator<(const ModelPlace &a, const ModelPlace &b) { return a.base() < b.base(); }

extern "C" {
void sortModels_partial(ModelPlace first, ModelPlace middle, ModelPlace last, DrawnFirst compare);
const ModelPointer &sortModels_median(const ModelPointer &a, const ModelPointer &b, const ModelPointer &c, DrawnFirst compare);
ModelPlace sortModels_partition(ModelPlace first, ModelPlace last, Model *pivot, DrawnFirst compare);
void sortModels_insertion(ModelPlace first, ModelPlace last, DrawnFirst compare);
void sortModels_linearInsert(ModelPlace last, Model *model, DrawnFirst compare);
void sortModels_adjustHeap(ModelPlace first, s32 hole, s32 count, Model *model, DrawnFirst compare);
void sortModels_sortHeap(ModelPlace first, ModelPlace last, DrawnFirst compare);
void sortModels_pushHeap(ModelPlace first, s32 hole, s32 top, Model *model, DrawnFirst compare);
Model **std_vector_SceneryModel_copyBackward(Model *const *first, Model *const *last, Model **end);    /* std::copy_backward */
}

/* std::__introsort_loop: puts smaller ones and greater ones into two halves until only 16 are left. If the halves are too uneven,
 * the rest is sorted as a heap. */
extern "C" void sortModels_introsort(ModelPlace first, ModelPlace last, s32 depth, DrawnFirst compare)
{
    while (last - first > 16) {
        if (depth == 0) {
            sortModels_partial(first, last, last, compare);
            return;
        }
        --depth;
        ModelPlace cut = sortModels_partition(
            first, last, ModelPointer(sortModels_median(*first, *(first + (last - first) / 2), *(last - 1), compare)), compare);
        sortModels_introsort(cut, last, depth, compare);
        last = cut;
    }
}

/* std::__final_insertion_sort: the last step, when each model is near its place. */
extern "C" void sortModels_finish(ModelPlace first, ModelPlace last, DrawnFirst compare)
{
    if (last - first > 16) {
        sortModels_insertion(first, first + 16, compare);
        ModelPlace end = last;
        for (ModelPlace place = first + 16; place != end; ++place)
            sortModels_linearInsert(place, ModelPointer(*place), compare);
    } else {
        sortModels_insertion(first, last, compare);
    }
}

static inline void makeHeap(ModelPlace first, ModelPlace last, DrawnFirst compare)
{
    if (last - first < 2)
        return;
    s32 count = last - first;
    s32 parent = (count - 2) / 2;
    while (true) {
        sortModels_adjustHeap(first, parent, count, *(first + parent), compare);
        if (parent == 0)
            return;
        parent--;
    }
}

static inline void popHeap(ModelPlace first, ModelPlace last, ModelPlace result, Model *model, DrawnFirst compare)
{
    *result = *first;
    sortModels_adjustHeap(first, 0, last - first, model, compare);
}

/* std::partial_sort */
extern "C" void sortModels_partial(ModelPlace first, ModelPlace middle, ModelPlace last, DrawnFirst compare)
{
    makeHeap(first, middle, compare);
    for (ModelPlace place = middle; place < last; ++place) {
        if (isBefore(*place, *first))
            popHeap(first, middle, place, *place, compare);
    }
    sortModels_sortHeap(first, middle, compare);
}

/* std::__median: the middle one of three. */
extern "C" const ModelPointer &sortModels_median(const ModelPointer &a, const ModelPointer &b, const ModelPointer &c, DrawnFirst)
{
    if (isBefore(a, b)) {
        if (isBefore(b, c))
            return b;
        return isBefore(a, c) ? c : a;
    }
    if (isBefore(a, c))
        return a;
    return isBefore(b, c) ? c : b;
}

/* std::__unguarded_partition */
extern "C" ModelPlace sortModels_partition(ModelPlace first, ModelPlace last, Model *pivot, DrawnFirst)
{
    while (true) {
        while (isBefore(*first, pivot))
            ++first;
        --last;
        while (isBefore(pivot, *last))
            --last;
        if (!(first < last))
            return first;
        Model *model = *first;
        *first = *last;
        *last = model;
        ++first;
    }
}

static inline ModelPlace moveUp(ModelPlace first, ModelPlace last, ModelPlace end)
{
    return ModelPlace(std_vector_SceneryModel_copyBackward(first.base(), last.base(), end.base()));
}

/* std::__insertion_sort */
extern "C" void sortModels_insertion(ModelPlace first, ModelPlace last, DrawnFirst compare)
{
    if (first == last)
        return;
    for (ModelPlace place = first + 1; place != last; ++place) {
        Model *model = *place;
        if (isBefore(model, *first)) {
            moveUp(first, place, place + 1);
            *first = model;
        } else {
            sortModels_linearInsert(place, model, compare);
        }
    }
}

/* std::sort_heap */
extern "C" void sortModels_sortHeap(ModelPlace first, ModelPlace last, DrawnFirst compare)
{
    while (last - first > 1) {
        ModelPlace end = last--;
        popHeap(first, end - 1, end - 1, *(end - 1), compare);
    }
}

/* std::__adjust_heap */
extern "C" void sortModels_adjustHeap(ModelPlace first, s32 hole, s32 count, Model *model, DrawnFirst compare)
{
    s32 top = hole;
    s32 child = 2 * hole + 2;
    while (child < count) {
        if (isBefore(*(first + child), *(first + (child - 1))))
            child--;
        *(first + hole) = *(first + child);
        hole = child;
        child = 2 * (child + 1);
    }
    if (child == count) {
        *(first + hole) = *(first + (child - 1));
        hole = child - 1;
    }
    sortModels_pushHeap(first, hole, top, model, compare);
}

/* std::__push_heap */
extern "C" void sortModels_pushHeap(ModelPlace first, s32 hole, s32 top, Model *model, DrawnFirst)
{
    s32 parent = (hole - 1) / 2;
    while (hole > top && isBefore(*(first + parent), model)) {
        *(first + hole) = *(first + parent);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    *(first + hole) = model;
}
