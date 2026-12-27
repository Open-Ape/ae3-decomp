#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
M2C_UNK EntityTransform_construct();
M2C_UNK EntityTransform_constructFromName();
void vector_insert_ReviveEntityPoint();

/* Adds a place where the player returns, given by the name of a marked place in the stage; its touch boxes are added
 * afterwards. */
void IReviveEntity_addPoint(void **container, const void *key)
{
    u8 scratch[0xD0] __attribute__((aligned(16)));
    void *data;
    void **end;
    void *entry;
    void *current;
    void *owner;
    void *storage;

    M2C_FIELD(scratch, s128 *, 0x0) = M2C_FIELD(key, s128 *, 0);
    M2C_FIELD(scratch, s128 *, 0x10) = M2C_FIELD(key, s128 *, 0x10);
    storage = _Znwj(0xB0);
    entry = storage;
    data = storage + 0x30;
    M2C_FIELD(scratch, s128 *, 0x20) = M2C_FIELD(scratch, s128 *, 0x0);
    M2C_FIELD(scratch, s128 *, 0x30) = M2C_FIELD(scratch, s128 *, 0x10);
    owner = *container;
    M2C_FIELD(storage, s128 *, 0x10) = M2C_FIELD(scratch, s128 *, 0x0);
    M2C_FIELD(storage, s32 *, 4) = (s32) ((M2C_FIELD(owner, s32 *, 0xA8) - M2C_FIELD(owner, s32 *, 0xA4)) >> 2);
    M2C_FIELD(storage, void **, 0) = owner;
    M2C_FIELD(storage, s128 *, 0x20) = M2C_FIELD(scratch, s128 *, 0x30);

    EntityTransform_construct(data);
    M2C_FIELD(entry, s32 *, 0xA0) = 0;
    M2C_FIELD(entry, s32 *, 0xA4) = 0;
    M2C_FIELD(entry, s32 *, 0xA8) = 0;
    M2C_FIELD(scratch, void **, 0xC0) = entry;
    EntityTransform_constructFromName((scratch + 0x50), scratch, 1);
    current = *container;
    M2C_FIELD(entry, s128 *, 0x30) = M2C_FIELD(scratch, s128 *, 0x50);
    end = M2C_FIELD(current, void ***, 0xA8);
    M2C_FIELD(entry, s128 *, 0x40) = M2C_FIELD(scratch, s128 *, 0x60);
    M2C_FIELD(entry, s128 *, 0x50) = M2C_FIELD(scratch, s128 *, 0x70);
    M2C_FIELD(entry, s128 *, 0x60) = M2C_FIELD(scratch, s128 *, 0x80);
    M2C_FIELD(entry, s128 *, 0x70) = M2C_FIELD(scratch, s128 *, 0x90);
    M2C_FIELD(entry, s128 *, 0x80) = M2C_FIELD(scratch, s128 *, 0xA0);
    M2C_FIELD(entry, s128 *, 0x90) = M2C_FIELD(scratch, s128 *, 0xB0);

    if (end != M2C_FIELD(current, void ***, 0xAC)) {
        if (end != NULL) {
            *end = M2C_FIELD(scratch, void **, 0xC0);
        }
        M2C_FIELD(current, void ***, 0xA8) = end + 1;
    } else {
        vector_insert_ReviveEntityPoint(current + 0xA4, end, (scratch + 0xC0));
    }
}
