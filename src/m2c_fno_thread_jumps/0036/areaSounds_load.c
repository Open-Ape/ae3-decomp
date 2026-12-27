#include "common.h"
#include "m2c_macros.h"
typedef struct String String;
typedef struct { void *node; } Iterator;

/* The C++ iterator result occupies the first argument on the EE. */
Iterator *tree_find_SoundResourceSlot(void *, void *, const void *);
Iterator *tree_insertNear_SoundResourceSlot(void *, void *, void *, const void *);
void SoundEffectManager_removeResource(void *, const char *);
void **tree_lowerBound_SoundResourceSlot(void **, void *, void *);
void SoundResourceSlot_load(u8 *, s32, s32);
void pair_destruct_SoundResourceSlot(s32 *);
void tree_makeIterator_SoundResourceSlot(void *, s32);
u8 **map_get_SoundResourceSlot(void *, void *);
void tree_copyIterator_SoundResourceSlot(s32 *, void *);
void string_constructCopy(void *, const void *);
String *string_assign(void *, const void *);
s32 string_compare(const void *, const void *);
s32 memcmp(const void *, const void *, u32);
extern void *D_00697D4C;
extern _Bool D_0072BFB4;
extern s32 D_00744D28;
extern void *D_00744D58;

/* Loads the sound effects that belong to one area and drops those of the area before; nothing happens for areas
 * without own sounds. */
/* matching device: disable jump threading to keep the two iterator tests separate. */
void areaSounds_load(void **key) {
    u8 sp[0xB0] __attribute__((aligned(16)));
    s32 insert;
    s32 order;
    u32 length;
    u32 oldLength;
    void *data;
    void *entry;
    void *name;

    data = *key;
    {
        /* matching device: stage the value before releasing t7. */
        register u32 staged asm("t7") = M2C_FIELD(D_00744D58, u32 *, -0xC);
        __asm__("" : "+r"(staged));
        oldLength = staged;
    }
    length = M2C_FIELD(data, u32 *, -0xC);
    M2C_FIELD(sp, u32 *, 0xA0) = length;
    {
        /* matching device: keep the store value in t7 until the address is ready. */
        register u32 value asm("t7") = oldLength;
        M2C_FIELD(sp, u32 *, 0xA4) = value;
    }
    order = memcmp(data, D_00744D58, *(s32 *)((oldLength < length) ? &M2C_FIELD(sp, u32 *, 0xA4) : &M2C_FIELD(sp, u32 *, 0xA0)));
    if (order == 0) {
        order = M2C_FIELD(sp, u32 *, 0xA0) - M2C_FIELD(sp, u32 *, 0xA4);
    }
    if (order != 0) {
        tree_find_SoundResourceSlot(sp, &D_00744D28, key);
        M2C_FIELD(sp, s32 *, 0x10) = D_00744D28;
        if (M2C_FIELD(sp, s32 *, 0x0) != D_00744D28) {
            if (M2C_FIELD(D_00744D58, u32 *, -0xC) != 0) {
                tree_find_SoundResourceSlot(&M2C_FIELD(sp, s32 *, 0x20), &D_00744D28, &D_00744D58);
                M2C_FIELD(sp, s32 *, 0x30) = D_00744D28;
                if (M2C_FIELD(sp, s32 *, 0x20) != D_00744D28) {
                    /* matching device: prepare the one-byte insert test before the tree lookup. */
                    insert = 0;
                    tree_lowerBound_SoundResourceSlot(&M2C_FIELD(sp, void **, 0x40), &D_00744D28, &D_00744D58);
                    tree_makeIterator_SoundResourceSlot(&M2C_FIELD(sp, s32 *, 0x50), D_00744D28);
                    if ((M2C_FIELD(sp, void **, 0x40) == M2C_FIELD(sp, void **, 0x50)) || ((string_compare(&D_00744D58, M2C_FIELD(sp, void **, 0x40) + 0x10) < 0))) {
                        insert = 1;
                    }
                    if ((insert & 255) != 0) {
                        M2C_FIELD(sp, void **, 0x70) = M2C_FIELD(sp, void **, 0x40);
                        string_constructCopy(&M2C_FIELD(sp, s32 *, 0x80), &D_00744D58);
                        M2C_FIELD(sp, s32 *, 0x84) = 0;
                        tree_copyIterator_SoundResourceSlot(&M2C_FIELD(sp, s32 *, 0x90), &M2C_FIELD(sp, void **, 0x70));
                        tree_insertNear_SoundResourceSlot(&M2C_FIELD(sp, void **, 0x60), &D_00744D28, &M2C_FIELD(sp, s32 *, 0x90), &M2C_FIELD(sp, s32 *, 0x80));
                        M2C_FIELD(sp, void **, 0x40) = M2C_FIELD(sp, void **, 0x60);
                        pair_destruct_SoundResourceSlot(&M2C_FIELD(sp, s32 *, 0x80));
                    }
                    entry = M2C_FIELD(M2C_FIELD(sp, void **, 0x40), void **, 0x14);
                    name = M2C_FIELD(entry, void **, 0);
                    M2C_FIELD(entry, _Bool *, 0x10) = 0;
                    *(u8 *)(name + M2C_FIELD(name, s32 *, -0xC)) = D_0072BFB4;
                    SoundEffectManager_removeResource(D_00697D4C, M2C_FIELD(entry, void **, 0));
                }
            }
            SoundResourceSlot_load(*map_get_SoundResourceSlot(&D_00744D28, key), 0, 0);
            string_assign(&D_00744D58, key);
        }
    }
}
