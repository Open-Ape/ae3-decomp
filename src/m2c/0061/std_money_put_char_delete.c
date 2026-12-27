#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_locale_facet_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK std_money_put_char_vtable;

/* Destroys the locale component that writes money amounts to a stream and frees its memory. */
void std_money_put_char_delete(M2C_UNK **arg0) {
    *arg0 = &std_money_put_char_vtable;
    std_locale_facet_destruct_base(arg0);
    operator_delete(arg0);
}
