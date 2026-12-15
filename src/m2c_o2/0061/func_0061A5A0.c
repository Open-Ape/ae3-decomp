#include "common.h"

typedef struct { u8 bytes[4]; } Word;

Word *func_0061A5A0(Word *out, const u8 *self)
{
    *out = *(const Word *)(self + 0x24);
    return out;
}
