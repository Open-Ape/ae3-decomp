#include "common.h"
#include "m2c_macros.h"

M2C_UNK TagHandler_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK StreamTagHandler_vtable;

/* Destroys the handler for the tag stream and frees its memory. */
void StreamTagHandler_delete(M2C_UNK **arg0) {
    *arg0 = &StreamTagHandler_vtable;
    TagHandler_destruct_base(arg0);
    operator_delete(arg0);
}
