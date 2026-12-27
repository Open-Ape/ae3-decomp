#include "common.h"

typedef struct { u8 pad[0x10]; char *h10; } U;
typedef struct { u8 pad[8]; U *u; u8 pad2[0x4EC]; u8 a4F8[4]; } S;
extern char *D_006A663C;
s32 strncmp(const char *, const char *, u32);
void zak_gnd_Machine_dispatch(void *, s32);
void enemy_ActionMachine_dispatch(void *, s32);

/* When the damage spin finishes, lets an enemy that stands still by its idle option attack on the spot and any other
 * approach, and ends the flash. */
void GroundContinuation_ApproachOrAttackAfterDamageSpin_run(void *a, void *t, S *p) {
    if (strncmp(p->u->h10 + 0x100, D_006A663C, 3) == 0) {
        zak_gnd_Machine_dispatch(t, 12);
    } else {
        zak_gnd_Machine_dispatch(t, 2);
    }
    enemy_ActionMachine_dispatch(p->a4F8, 1);
}
