#include "common.h"
#include "m2c_macros.h"

M2C_UNK _localeconv_r(void *);
extern void *_impure_ptr;

void * localeconv(void) {
    return _localeconv_r(_impure_ptr);
}
