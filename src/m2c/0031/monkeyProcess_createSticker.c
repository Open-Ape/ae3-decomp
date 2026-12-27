#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *operator_new(s32);
void monkey_StickerProcess_construct(void *, s32, s32, s32);

void *monkeyProcess_createSticker(s32 arg0, s32 arg1, s32 arg2) {
    void *p = operator_new(0x1C);
    monkey_StickerProcess_construct(p, arg0, arg1, arg2);
    return p;
}
