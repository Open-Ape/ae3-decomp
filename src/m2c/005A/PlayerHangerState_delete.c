#include "common.h"
#include "m2c_macros.h"

M2C_UNK PlayerBody_showGadget(void *);
M2C_UNK PlayerState_deleteInner(M2C_UNK **);
M2C_UNK PlayerGrip_release(s32);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK PlayerState_vtable;
extern M2C_UNK PlayerHangerState_vtable;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    s32 temp_t6;
    void *temp_t6_2;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerHangerState_vtable;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_t6 != 0) {
        PlayerGrip_release(temp_t6);
    }
    temp_t6_2 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_t6_2, s8 *, 0x478) = 1;
    PlayerBody_showGadget(temp_t6_2);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerState_vtable;
    PlayerState_deleteInner(arg0);
    if (release)
        operator_delete(arg0);
}

/* On leaving the hanging state, releases any attached grip and shows the gadget again. */
void PlayerHangerState_destruct(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

/* Ends hanging and frees the memory of the state. */
void PlayerHangerState_delete(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
