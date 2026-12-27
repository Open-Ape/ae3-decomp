#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 q[4]; } Q4;
typedef struct { u8 pad[0xA10]; Q4 m; u8 pad2[0x40]; u8 flag; } S;
/* Tells the boat where the right hand of the player is, so that the oar on that side points to it in this frame. */
void VehicleBoatInterface_setRightHand(void *arg0, s128 *arg1) {
    S *p = M2C_FIELD(arg0, S **, 4);
    s128 t = arg1[0];
    p->flag = 1;
    p->m.q[0] = t;
    p->m.q[1] = arg1[1];
    p->m.q[2] = arg1[2];
    p->m.q[3] = arg1[3];
}
