#include "common.h"

void *memcpy(s32, s32, s32);

/* std::char_traits<char>::copy (memcpy is memcpy); string_S_copy_chars_iterator drops its result.
 * matching device: the inlined copy keeps the result in a variable; the call stays a jal with its own epilogue. */
static inline void *copy(s32 dst, s32 src, s32 n) {
    void *start = memcpy(dst, src, n);
    return start;
}

/* Copies the characters between two string iterators into the memory of a new string. */
void string_S_copy_chars_iterator(s32 arg0, s32 arg1, s32 arg2) {
    copy(arg0, arg1, arg2 - arg1);
}
