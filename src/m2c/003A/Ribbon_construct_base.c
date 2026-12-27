#include "common.h"
#include "m2c_macros.h"
void intVector_insertCopies();
M2C_UNK vector_insertCopies_RibbonSample();
void *memmove(void *, const void *, u32);

/* Makes an empty ribbon with room for a number of points; copy for derived classes, which nothing calls. */
void Ribbon_construct_base(void *self, u32 count) {
    u8 sp[0x50] __attribute__((aligned(16)));
    s32 begin;
    s32 *cursor;
    s32 size;
    s32 position;
    s32 removed;
    s32 end;
    s32 index;
    u32 requested;
    void *object;

    void *first = self + 0xC;
    object = self;
    requested = count;
    M2C_FIELD(object, u32 *, 0) = count;
    M2C_FIELD(object, s32 *, 4) = 0;
    M2C_FIELD(object, s8 *, 8) = 0;
    M2C_FIELD(object, s32 *, 0xC) = 0;
    M2C_FIELD(object, s32 *, 0x10) = 0;
    M2C_FIELD(object, s32 *, 0x14) = 0;
    M2C_FIELD(object, s32 *, 0x18) = 0;
    M2C_FIELD(object, s32 *, 0x1C) = 0;
    M2C_FIELD(object, s32 *, 0x20) = 0;
    /* matching device: finish clearing both vectors before setup. */
    asm("" : : : "memory");
    vector_insertCopies_RibbonSample(first, 0, requested, (sp + 0x20));
    void *second = object + 0x18;
    end = M2C_FIELD(object, s32 *, 0x1C);
    begin = M2C_FIELD(object, s32 *, 0x18);
    size = (s32) ((s32)end - (s32)begin) >> 2;
    M2C_FIELD(sp, s32 *, 0x48) = 0;
    if (requested < (u32) size) {
        position = begin + requested * 4;
        memmove((void *)position, (void *)end, 0);
        removed = end - position;
        removed = removed >> 2;
        removed *= 4;
        M2C_FIELD(object, s32 *, 0x1C) = (s32) (M2C_FIELD(object, s32 *, 0x1C) - removed);
    } else {
        intVector_insertCopies(second, end, requested - size, (sp + 0x48));
    }
    if ((s32) requested > 0) {
        cursor = M2C_FIELD(object, s32 **, 0x18);
        index = 0;
        do {
            *cursor = 0;
            index += 1;
            cursor++;
        } while (index < (s32) requested);
    }
}
