#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK Posture_vtable;

/* Destroys the part that keeps a transform for the next frame and frees its memory. */
void BufferedPosture_delete(M2C_UNK **arg0) {
    *arg0 = &Posture_vtable;
    operator_delete(arg0);
}
