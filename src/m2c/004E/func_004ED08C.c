#include "common.h"



typedef struct { char unused; } DestroyTag;
void func_004ED08C(u8 *a, u8 *b, DestroyTag tag)
{
    while (a != b) {
        a += 0x2c;
    }
}
