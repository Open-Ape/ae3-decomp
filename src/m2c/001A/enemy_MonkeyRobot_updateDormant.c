#include "common.h"
#include "game/enemies/enemy_MonkeyRobot.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { u8 pad[0x30]; v4si q30; } T;
int getPlayer(void);
void *enemyPoints_findContainingTriangle(void **, v4si *);
int zak_srb_nrm_Machine_dispatch(void *, s32);

/* Wakes the dormant robot when the player is inside one of its navigation triangles. */
s32 enemy_MonkeyRobot_updateDormant(enemy_MonkeyRobot *p, void *q) {
    v4si v;
    if (p->unknown_3A0 != NULL) {
        v4si tmp = ((T *)getPlayer())->q30;
        /* matching device: finish the vector load before setting up the next call. */
        __asm__("" : "+r"(tmp));
        v = tmp;
        if (enemyPoints_findContainingTriangle(p->unknown_3A0, &v) != NULL) {
            zak_srb_nrm_Machine_dispatch(q, 2);
        }
    }
    return 0;
}
