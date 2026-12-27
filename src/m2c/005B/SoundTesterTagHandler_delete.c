#include "common.h"
#include "m2c_macros.h"

M2C_UNK TagHandler_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK SoundTesterTagHandler_vtable;

/* Destroys the handler for text tags of the sound tests and gives back its memory. */
void SoundTesterTagHandler_delete(M2C_UNK **arg0) {
    *arg0 = &SoundTesterTagHandler_vtable;
    TagHandler_destruct_base(arg0);
    operator_delete(arg0);
}
