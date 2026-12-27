#include "common.h"
#include "dropped_gadget.h"

/* Two 16-byte vectors; layout inferred from the copies. */
typedef struct Pair {
    u128 a;
    u128 b;
} Pair;

extern Pair D_00705830;
extern Pair D_00705850;
extern Pair D_00705870;
extern Pair D_00705890;
extern s32 playerStatus;
s32 droppedGadget_exists(void);
s32 droppedGadget_getKind(void);
void monkeyBody_showEmotionWithSound(s32, Pair *, Pair *);

/* Picks one of three value pairs by mode and passes it on with a fixed second pair. */
void monkey_PickUpGadgetProcess_showFoundGadget(s32 *self) {
    Pair arg;
    Pair tmp;

    if (droppedGadget_exists() == 0) return;
    if (droppedGadget_getKind() == DROPPED_NET) {
        tmp = D_00705830;
        arg = tmp;
    } else if (playerStatus == 0) {
        tmp = D_00705850;
        arg = tmp;
    } else {
        tmp = D_00705870;
        arg = tmp;
    }
    tmp = D_00705890;
    monkeyBody_showEmotionWithSound(self[1], &arg, &tmp);
}
