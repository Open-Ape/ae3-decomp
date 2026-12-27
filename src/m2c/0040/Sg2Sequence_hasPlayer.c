#include "common.h"

s32 Sg2Mod_isActive();
typedef struct { s32 f[32]; } S_E440;
extern S_E440 D_0074E440[];

/* Tells whether the player of a music sequence is still in use; nothing calls this. */
s32 Sg2Sequence_hasPlayer(s32 arg0) {
    if (arg0 >= 0) {
        return Sg2Mod_isActive(D_0074E440[arg0].f[2]);
    }
    return 0;
}
