#include "common.h"
#include "m2c_macros.h"

M2C_UNK XML_ParserFree(s32);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK XmlReader_vtable;

void XmlReader_delete(M2C_UNK **arg0) {
    s32 temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &XmlReader_vtable;
    temp_t6 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t6 != 0) {
        XML_ParserFree(temp_t6);
    }
    operator_delete(arg0);
}
