#include "common.h"

typedef struct Blk {
    u128 a;
    u128 b;
} Blk;

s32 text_addFile(s32 a, s32 b, Blk *blk, s32 n);

/* Makes the texts about the monkeys of an area available from data that the caller has loaded already. */
void textFiles_addMonkeyText(Blk *src, s32 a, s32 b)
{
    Blk blk = *src;
    text_addFile(a, b, &blk, 1);
}
