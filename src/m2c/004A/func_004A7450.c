#include "common.h"
#include "m2c_macros.h"

void *func_004A7418(void);
void *func_004A916C(void *, void *);

void *func_004A7450(void *arg0) {
    return func_004A916C(func_004A7418(), M2C_FIELD(arg0, void **, 4));
}
