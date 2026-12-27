#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(void *);
extern M2C_UNK PlayerRope_vtable;

/* Destroys the part iRope of the player and frees its memory. */
void PlayerRope_delete(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerRope_vtable;
    operator_delete(M2C_FIELD(arg0, void **, 8));
    PlayerGrip_destruct_base(arg0);
    operator_delete(arg0);
}
