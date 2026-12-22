#include "common.h"
typedef struct Bigint { struct Bigint *next; s32 k, maxwds, sign, wds; u32 x[1]; } Bigint;
Bigint *func_00433F98(void *, s32);
Bigint *func_004343E8(void *ptr, s32 i) { Bigint *b = func_00433F98(ptr, 1); b->x[0] = i; b->wds = 1; return b; }
