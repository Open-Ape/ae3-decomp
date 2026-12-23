#include "common.h"

void *_Znwj(u32);
void PieceEntity_construct(void *, s32, s128, s128);

void *PieceEntity_create(s32 arg0, s128 arg1, s128 arg2)
{
    void *entry = _Znwj(0x80);
    PieceEntity_construct(entry, arg0, arg1, arg2);
    return entry;
}
