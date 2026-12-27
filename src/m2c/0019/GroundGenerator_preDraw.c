#include "common.h"
#include "m2c_macros.h"

void Zenmai_preDraw(void *);
void ThrownEnemy_preDraw(void *);
s32 Puppet_replaceTextureNumber(s32 *, s32, s32);
s32 Puppet_getMarkMatrix(void *, s32, s128 *);
void Puppet_preDraw(void *);

/* The two indexed lookups each use an eight-byte record stride. */
s32 GroundGenerator_preDraw(u8 *self)
{
    void **cursor;
    s32 i;
    s32 count;
    s32 first = M2C_FIELD(self, s32 *, 0x7BC) * 8;
    s32 id = M2C_FIELD(self, s32 *, 0x7C0);
    i = 0;
    Puppet_replaceTextureNumber(M2C_FIELD(self, s32 **, 0x14), id, M2C_FIELD(self + first, s32 *, 0x7B0));

    s32 offset = M2C_FIELD(self, s32 *, 0x814) * 8;
    s32 second = M2C_FIELD(self, s32 *, 0x818);
    s32 *object = M2C_FIELD(self, s32 **, 0x14);
    Puppet_replaceTextureNumber(object, second, M2C_FIELD(self + offset, s32 *, 0x808));
    do {
        /* matching device: keep the loop index live across the two setup calls. */
        while (0) {}
        u8 *item = self + i * 0xD0;
        ++i;
        Zenmai_preDraw(item + 0x510);
    } while (i < 3);

    count = 0;
    Puppet_preDraw(M2C_FIELD(self, void **, 0x14));
    Puppet_getMarkMatrix(M2C_FIELD(self, void **, 0x14), M2C_FIELD(self, s32 *, 0x18), (s128 *)(self + 0x20));
    /* matching device: read the list state after the matrix update. */
    asm volatile("" ::: "memory");
    cursor = (void **)(self + 0x8D4);
    if (M2C_FIELD(self, s32 *, 0x8D0)) {
        do {
            void *entry = *cursor++;
            if (entry)
                ThrownEnemy_preDraw(entry);
            ++count;
        } while (M2C_FIELD(self, s32 *, 0x8D0) && count < 16);
    }
    return 0;
}
