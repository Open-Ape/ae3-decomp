#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK DebugPrimitive_vtable;

/* Destroys the color entry of a series of lines and frees its memory; never needed, because these shapes live in the
 * shared buffer or on the stack. */
void DebugPrimitive_BatchColor_delete(M2C_UNK **arg0) {
    *arg0 = &DebugPrimitive_vtable;
    operator_delete(arg0);
}
