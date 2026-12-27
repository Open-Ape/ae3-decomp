#include "common.h"

typedef struct { s32 key; s32 val; } E;
typedef struct { u8 pad[0x5C]; s32 h5C; } C;
typedef struct { u8 pad[0x74C]; C *h74C; } T;
extern E D_00646DB8[];

/* Sorts the score of a match into one of seven kinds, which decide how the rolling digits come to rest. */
s32 FortuneSynastry_getScoreKind(T *p) {
    s32 i;
    s32 x;
    for (i = 0; D_00646DB8[i].key != -1; i++) {
        if (D_00646DB8[i].key == p->h74C->h5C) {
            break;
        }
    }
    if (D_00646DB8[i].key != -1) {
        return D_00646DB8[i].val;
    }
    x = p->h74C->h5C;
    if (x < 30) {
        return 4;
    }
    return x < 80 ? 5 : 6;
}
