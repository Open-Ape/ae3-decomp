#include "common.h"
#include "m2c_macros.h"

M2C_UNK deque_popBackAux_DamageRecord();

typedef struct {
    u8 pad[0x18];
    s32 *cur;
    s32 *base;
} Stack005C3090;

/* Removes the oldest hit from the list after its damage was counted. */
void deque_popBack_DamageRecord(Stack005C3090 *arg0) {
    if (arg0->cur != arg0->base) {
        arg0->cur--;
    } else {
        deque_popBackAux_DamageRecord(arg0);
    }
}
