#include "common.h"

extern u8 PathSequenceDestroyer_vtable[];
extern u8 D_00696C90[];
s32 NameMap_forEachWithDestroyer(void *, void *);
s32 PathSequenceDestroyer_destruct(void *);
s32 NameMap_clear(void *);

/* Deletes all motion sequences of the monkeys when the game drops its static data. */
void pathSequencePlayer_unloadSequences(void) {
    void *obj[1];

    obj[0] = PathSequenceDestroyer_vtable;
    NameMap_forEachWithDestroyer(D_00696C90, obj);
    PathSequenceDestroyer_destruct(obj);
    NameMap_clear(D_00696C90);
}
