#include "common.h"

typedef struct { s128 a, b, c, d; } E_3A5988;
typedef struct { u8 pad[0x24]; s32 n; u8 pad2[0x18]; E_3A5988 e[1]; } S_3A5988;

/* Adds a pair of names: if the player starts at the first place, the vehicle starts at the second; there is no check
 * against the limit of 16. */
void VehicleEntitySettings_addSpawnPair(S_3A5988 *arg0, s128 *arg1, s128 *arg2) {
    s32 n = arg0->n;
    arg0->e[n].a = arg1[0];
    arg0->n = n + 1;
    arg0->e[n].b = arg1[1];
    arg0->e[n].c = arg2[0];
    arg0->e[n].d = arg2[1];
}
