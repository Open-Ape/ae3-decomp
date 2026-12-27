#include "common.h"
#include "m2c_macros.h"

void operator_delete();
extern M2C_UNK (*D_0069E690)();
extern M2C_UNK (*D_0069E694)();
extern M2C_UNK std_locale_facet_vtable;

/* Destroys a locale component of the base class and frees its memory. */
void std_locale_facet_delete(M2C_UNK **arg0) {
    *arg0 = &std_locale_facet_vtable;
    operator_delete(arg0);
}
