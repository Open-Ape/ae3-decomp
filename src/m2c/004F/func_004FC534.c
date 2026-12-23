#include "common.h"
#include "m2c_macros.h"

void _ZN8Animator7NodeSet25createBasicLocalTransformEv(void *);
s32 func_001BEA74(s32, const void *);
int func_001BEAB8(void);
int func_0023C194(void *, void *, s32);
s32 func_00246F88(void *, s32);
void Octaword_fromText(void *, const void *);
extern M2C_UNK D_006AEB18;
extern M2C_UNK D_006EA440;
extern M2C_UNK D_006EA458;

void func_004FC534(void *self, void *owner, const void *key, const void *name, s8 mode)
{
    u8 buffer[0x60] __attribute__((aligned(16)));
    void *fallback;
    s32 result;
    s32 table;
    s32 index;
    int needsTransform;
    u8 flag;
    void *nodes;
    void *object;
    void *record;
    void *copy;
    void *entry;

    M2C_FIELD(self, void **, 4) = owner;
    record = self;
    copy = record + 0x10;
    M2C_FIELD(record, s32 *, 8) = 0;
    flag = mode & 0xFF;
    M2C_FIELD(self, s128 *, 0x10) = M2C_FIELD(key, const s128 *, 0);
    M2C_FIELD(self, M2C_UNK **, 0) = &D_006AEB18;
    M2C_FIELD(self, s128 *, 0x20) = M2C_FIELD(key, const s128 *, 0x10);
    Octaword_fromText(buffer, name);
    result = func_00246F88(&D_006EA440, func_001BEAB8());
    table = result;
    entry = (void *)func_001BEA74(result, buffer);
    if (!entry) {
        fallback = buffer + 0x40;
        Octaword_fromText(fallback, &D_006EA458);
        entry = (void *)func_001BEA74(table, fallback);
    }
    M2C_FIELD(record, f32 *, 0x40) = M2C_FIELD(entry, f32 *, 0x24);
    M2C_FIELD(record, f32 *, 0x44) = M2C_FIELD(entry, f32 *, 0x20);
    M2C_FIELD(record, f32 *, 0x48) = M2C_FIELD(entry, f32 *, 0x30);
    index = func_0023C194(M2C_FIELD(record, void **, 4), copy, 0);
    object = M2C_FIELD(record, void **, 4);
    int offset = index * 0x30;
    /* matching device: compute the node offset before storing the index. */
    __asm__("sw %1,%0" : "=m"(M2C_FIELD(record, s32 *, 0x30)) : "r"(index), "r"(offset));
    needsTransform = M2C_FIELD(object, s32 *, 0xD4) == 0;
    nodes = object + 0xC0;
    M2C_FIELD(record, s32 *, 0x34) = M2C_FIELD(offset + M2C_FIELD(nodes, s32 *, 0x10), s32 *, 0x20);
    if (needsTransform)
        _ZN8Animator7NodeSet25createBasicLocalTransformEv(nodes);
    M2C_FIELD(record, s8 *, 0x3C) = flag;
    M2C_FIELD(record, s32 *, 0x38) = 0;
}
