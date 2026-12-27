/*
 * ModelOverrides::ModelOverrides(): nothing is different. ModelOverrides_construct is the same: the constructor stands twice
 * in the executable.
 *
 * The function is in a file of its own because it does not match in remora_object.cpp yet. The classes: include/game/models/remora_object.h.
 */
#include "common.h"

typedef struct {
    s8 hasTint, unknown_01[7];
    s8 hasFog, unknown_09[7];
    s8 hasContext, unknown_11[47];
    s32 textures, offsets, rotations, hiddenShapes, billboards;     /* pointers to lists */
    s8 unknown_54[12];
} ModelOverridesImpl;

ModelOverridesImpl *operator_new();        /* operator new */

void ModelOverrides_construct_base(ModelOverridesImpl **self)
{
    ModelOverridesImpl *impl;
    int none;

    impl = operator_new(0x60);
    *self = impl;
    impl->hasTint = 0;
    /* matching device: a block of its own for a part of the stores. */
    none = 0;
    do {
        impl->hasFog = none;
        impl->hasContext = none;
        impl->textures = none;
        impl->offsets = none;
        impl->rotations = none;
    } while (none);
    impl->hiddenShapes = none;
    impl->billboards = none;
}
