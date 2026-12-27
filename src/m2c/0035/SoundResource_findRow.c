#include "common.h"

typedef struct {
    s128 a;
    s128 b;
} Pair128;

typedef struct {
    u8 pad0[0x10];
    u8 **unk10;
} Inner;

typedef struct {
    Inner *p;
} Outer;

s32 ExdbSeDesc_findRow(u8 **arg0, Pair128 arg1);

/* Looks up a sound effect by name in the table of this loaded set of sounds and returns its row, or 0. */
s32 SoundResource_findRow(Outer *o, Pair128 v) {
    Pair128 t = v;
    return ExdbSeDesc_findRow(o->p->unk10, t);
}
