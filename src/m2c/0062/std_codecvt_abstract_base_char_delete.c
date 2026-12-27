#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_locale_facet_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK std_codecvt_abstract_base_char_vtable;

/* Destroys the abstract base of the locale component that converts between character encodings and frees its memory. */
void std_codecvt_abstract_base_char_delete(M2C_UNK **arg0) {
    *arg0 = &std_codecvt_abstract_base_char_vtable;
    std_locale_facet_destruct_base(arg0);
    operator_delete(arg0);
}
