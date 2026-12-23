#include "common.h"
#include "m2c_macros.h"

M2C_UNK _localeconv_r(void *);
extern void *D_006A1300;

void * localeconv(void) {
    return _localeconv_r(D_006A1300);
}
