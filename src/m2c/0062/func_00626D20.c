#include "common.h"

void *func_0042B16C(s32, s32, s32);

/* std::char_traits<char>::copy (func_0042B16C is memcpy); func_00626D20 drops its result.
 * matching device: the inlined copy keeps the result in a variable; the call stays a jal with its own epilogue. */
static inline void *copy(s32 dst, s32 src, s32 n) {
    void *start = func_0042B16C(dst, src, n);
    return start;
}

void func_00626D20(s32 arg0, s32 arg1, s32 arg2) {
    copy(arg0, arg1, arg2 - arg1);
}
