#include "common.h"

/* Returns the message stored in an exception for stream errors. */
s32 std_ios_base_failure_what(s32 arg0) {
    return arg0 + 4;
}
