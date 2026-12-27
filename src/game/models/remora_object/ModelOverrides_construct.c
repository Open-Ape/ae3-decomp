/*
 * ModelOverrides::ModelOverrides(): nothing is different. Model_getOverrides calls it.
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

void ModelOverrides_construct(ModelOverridesImpl **self)
{
    ModelOverridesImpl *impl;
    int none, zero;

    impl = operator_new(0x60);
    *self = impl;
    impl->hasTint = 0;
    /* matching device: a block of its own for a part of the stores, and a way over double for one of them. */
    none = 0;
    do {
        impl->hasFog = 0;
        impl->hasContext = none;
        impl->textures = (double)none;
        impl->offsets = 0;
        zero = 0;
        impl->rotations = zero;
        impl->hiddenShapes = zero;
    } while (none);
    impl->billboards = none;
}
