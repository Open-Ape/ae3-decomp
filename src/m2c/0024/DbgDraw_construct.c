#include "common.h"
#include "m2c_macros.h"

void *operator_new(M2C_UNK);

void DbgDraw_construct(void **arg0) {
    *arg0 = operator_new(2);
}
