#include "common.h"
#include "m2c_macros.h"
M2C_UNK **_Znwj(M2C_UNK);
typedef struct Entry Entry;
typedef struct Key Key;
Entry *entities_find(const Key *);
typedef struct {
    s128 a, b;
} Name;
Name Octaword_fromText(const char *);
void EntityState_construct_base();
void EntityState_changeTo();
extern f32 game_pictureTime;
extern M2C_UNK VDeactiveState_vtable;
extern M2C_UNK D_006DFEB8;

/* matching device: disable the first scheduling pass to keep the owner loads in order. */
void VDemoState_onPreDraw(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    M2C_UNK **object;
    /* matching device: pin index to its original register. */
    register u32 index asm("s2");
    /* matching device: retain the owner in a0 until the first lookup. */
    register void *owner asm("a0");
    void *entry;
    void *key;
    void *cursor;

    owner = M2C_FIELD(arg0, void **, 0x14);

    M2C_FIELD(owner, f32 *, 0x3B0) = (f32)(M2C_FIELD(owner, f32 *, 0x3B0) + game_pictureTime);
    void *base = owner + 0x80;
    /* matching device: form the table base before testing its count. */
    asm("" : "+r"(base));
    if (M2C_FIELD(owner, s32 *, 0x164) != 0) {
        index = 0;
        /* matching device: keep the counter initialization ahead of the cursor setup. */
        while (0) {}

        cursor = owner + 0x170;
        key = cursor;
        do {
            cursor += 0x20;
            entry = entities_find(key);
            if (entry != NULL) {
                M2C_FIELD(entry, _Bool *, 0x50) = 1;
            }
            index += 1;
            key = cursor;
        } while (index < (u32)M2C_FIELD(base, u32 *, 0xE4));
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x8A0) > 0) {
        object = _Znwj(0x40);
        *(Name *)sp = Octaword_fromText((const char *)&D_006DFEB8);
        EntityState_construct_base(object, sp);
        *object = &VDeactiveState_vtable;
        EntityState_changeTo(arg0, object);
    }
}
