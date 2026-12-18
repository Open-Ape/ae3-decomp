#include "common.h"
#include "m2c_macros.h"

void _ZN8Animator7NodeSet25createBasicLocalTransformEv(void *);
int func_0023C194(void *, void *, s32);
extern M2C_UNK D_006AEB30;

/* The 0x40-byte object keeps a copy of the lookup key and the selected node index. */
void func_004FC498(void *self, void *owner, const void *key, const void *name, s32 mode)
{
    M2C_FIELD(self, void **, 4) = owner;
    void *copy = self + 0x10;
    u32 flag = mode & 0xFF;
    M2C_FIELD(self, s32 *, 8) = 0;
    M2C_FIELD(self, s128 *, 0x10) = M2C_FIELD(key, const s128 *, 0);
    M2C_FIELD(self, M2C_UNK **, 0) = &D_006AEB30;
    M2C_FIELD(self, s128 *, 0x20) = M2C_FIELD(key, const s128 *, 0x10);

    s32 index = func_0023C194(owner, copy, 0);
    void *object = M2C_FIELD(self, void **, 4);
    s32 offset = index * 0x30;
    /* matching device: compute the node offset before storing the index, as in func_004FC534. */
    __asm__("sw %1,%0" : "=m"(M2C_FIELD(self, s32 *, 0x30)) : "r"(index), "r"(offset));
    int needsTransform = M2C_FIELD(object, s32 *, 0xD4) == 0;
    void *nodes = object + 0xC0;
    M2C_FIELD(self, s32 *, 0x34) = M2C_FIELD(offset + M2C_FIELD(nodes, s32 *, 0x10), s32 *, 0x20);
    if (needsTransform)
        _ZN8Animator7NodeSet25createBasicLocalTransformEv(nodes);
    M2C_FIELD(self, u8 *, 0x3C) = flag;
    M2C_FIELD(self, s32 *, 0x38) = 0;
}
