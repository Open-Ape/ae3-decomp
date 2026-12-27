#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(void *);
M2C_UNK vector_deleteAll_EventFlagList(s32, s32, M2C_UNK);
M2C_UNK tree_destruct_EventFlagList(void *);
void vector_destruct_EventFlagList(void *);
extern M2C_UNK EvInterface_vtable;
void _ZdlPv(void *);

/* Destroys the event part of an object and frees its memory. */
void EvInterface_delete(void *object)
{
    void *entry;
    void *allocation;
    s8 *field;
    s8 **field_ref;

    M2C_FIELD(object, M2C_UNK **, 0) = &EvInterface_vtable;
    entry = M2C_FIELD(object, void **, 4);
    if (entry != 0) {
        allocation = entry;
        field = (s8 *)entry + 0xC;
        field_ref = &field;
        vector_deleteAll_EventFlagList(*(s32 *)*field_ref, M2C_FIELD(allocation, s32 *, 0x10), 0);
        vector_destruct_EventFlagList((u8 *)entry + 0xC);
        tree_destruct_EventFlagList(entry);
        operator_delete(allocation);
    }
    _ZdlPv(object);
}
