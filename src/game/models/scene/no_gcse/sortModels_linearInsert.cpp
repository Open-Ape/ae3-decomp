#include "game/models/scene_model.h"

/* std::__unguarded_linear_insert, a part of the sorting in scene_sort.cpp: moves a model down until the one before it is drawn
 * earlier. The compiler option -fno-gcse of this folder gives the order of the instructions. */
extern "C" void sortModels_linearInsert(Model **last, Model *model, DrawnFirst)
{
    Model **previous = last - 1;
    while (isBefore(model, *previous)) {
        *last = *previous;
        last = previous;
        --previous;
    }
    *last = model;
}
