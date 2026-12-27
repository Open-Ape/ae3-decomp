#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 q[2]; } M2CBlk2;

/* Passes a command with its numbers to the listener, for example on and off times for the blinking of a fragment. */
void TrapBlut_sendCommand(M2C_UNK (***arg0)(void *, s128, s128), s128 *arg1, s128 a, s128 b) {
    ((void (*)()) (**arg0))(arg0, ({ M2CBlk2 bv_t = *(M2CBlk2 *)(arg1); bv_t; }), a, b);
}
