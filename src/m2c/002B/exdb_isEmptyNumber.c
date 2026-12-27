#include "common.h"

/* Tells whether a number cell of an exdb file was left empty, which the largest whole number marks. */
s32 exdb_isEmptyNumber(s32 *arg0) {
    return *arg0 == 0x7FFFFFFF;
}
