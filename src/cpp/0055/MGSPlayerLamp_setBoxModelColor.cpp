#include "common.h"

/* Two 16-byte vectors; layout inferred from the copies. */
struct Pair {
    u128 a;
    u128 b;
};

extern "C" {
extern Pair D_00700F30;
extern Pair D_00700F50;
extern Pair D_00700F70;
extern Pair D_00700F90;
void Model_replaceTexture(s32, Pair *, Pair *);

/* Picks one of three value pairs by mode and passes it on after a fixed pair. */
void MGSPlayerLamp_setBoxModelColor(void *self, s32 target, s32 mode) {
    Pair arg;
    Pair tmp;

    if (mode == 0) {
        tmp = D_00700F30;
        arg = tmp;
    } else if (mode == 1) {
        tmp = D_00700F50;
        arg = tmp;
    } else {
        tmp = D_00700F70;
        arg = tmp;
    }
    tmp = D_00700F90;
    Model_replaceTexture(target, &tmp, &arg);
}
}
