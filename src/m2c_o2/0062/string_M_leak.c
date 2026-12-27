#include "common.h"

void string_M_leak_hard();

/* Makes sure that a string owns its text alone, before a caller gets direct access to its characters. */
void string_M_leak(void **arg0) {
    if (((s32 *)*arg0)[-1] >= 0) {
        string_M_leak_hard(arg0);
    }
}
