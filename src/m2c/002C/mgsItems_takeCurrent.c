#include "common.h"

typedef struct { u128 v; } T;
typedef struct { u8 pad[0x60]; T *f60; } G;
extern G *D_00693A58;
void MGSItemanEntity_takeCurrent(G *);

static inline u128 Get(void) {
    if (D_00693A58->f60 != NULL) {
        return D_00693A58->f60->v;
    }
    return 0;
}

/* Takes the found item away after the player got it and returns its position, where the name of the item is shown. */
u128 mgsItems_takeCurrent(void) {
    u128 v;
    if (D_00693A58 == NULL) {
        return 0;
    }
    v = Get();
    MGSItemanEntity_takeCurrent(D_00693A58);
    return v;
}
