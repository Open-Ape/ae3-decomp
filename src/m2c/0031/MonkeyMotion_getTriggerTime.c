#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

typedef struct {
    s32 unk0;
    f32 unk4[8];
    f32 unk24;
} Unk313B34;

/* Gives the time of one of the trigger events of the motion, in seconds of real play. */
f32 MonkeyMotion_getTriggerTime(Unk313B34 *arg0, s32 arg1) {
    return *(f32 *)((u8 *)arg0 + (arg1 << 2) + 4) * arg0->unk24;
}
