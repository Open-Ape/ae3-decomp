#include "common.h"
#include "m2c_macros.h"

/* Converts a number of fields of a 50 Hz picture into the 59.94 Hz fields in which the demo data count. */
s32 palFieldsToNtscFields(s32 arg0) {
    return (s32) ((f32) arg0 * 1.1987998f);
}
