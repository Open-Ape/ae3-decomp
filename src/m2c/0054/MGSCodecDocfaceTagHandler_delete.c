#include "common.h"
#include "m2c_macros.h"

M2C_UNK TagHandler_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK MGSCodecDocfaceTagHandler_vtable;

/* Destroys and frees the handler for the tag "docface" together with the radio screen. */
void MGSCodecDocfaceTagHandler_delete(M2C_UNK **arg0) {
    *arg0 = &MGSCodecDocfaceTagHandler_vtable;
    TagHandler_destruct_base(arg0);
    operator_delete(arg0);
}
