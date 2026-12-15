#include "common.h"

typedef struct { u8 bytes[4]; } Word;

Word *func_0061A588(Word *out, const u8 *self)
{
    *out = *(const Word *)(self + 0x20);
    return out;
}
