#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK std_codecvt_char_vtable;

/* Constructs the locale's char conversion facet with the requested reference count. */
void std_codecvt_char_construct(M2C_UNK **arg0, s32 arg1) {
    std_locale_facet_construct_base(arg0, arg1);
    *arg0 = &std_codecvt_char_vtable;
}
