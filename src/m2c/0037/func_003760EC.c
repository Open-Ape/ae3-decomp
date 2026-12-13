#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(void *);
M2C_UNK func_005D8B84(s32, s32, M2C_UNK);
M2C_UNK func_005D95CC(void *);
M2C_UNK func_005D9660(void *);
extern M2C_UNK D_006B4F20;
void _ZdlPv(void *);

void func_003760EC(void *object)
{
    void *entry;
    void *allocation;
    s8 *field;
    s8 **field_ref;

    M2C_FIELD(object, M2C_UNK **, 0) = &D_006B4F20;
    entry = M2C_FIELD(object, void **, 4);
    if (entry != 0) {
        allocation = entry;
        field = (s8 *)entry + 0xC;
        field_ref = &field;
        func_005D8B84(*(s32 *)*field_ref, M2C_FIELD(allocation, s32 *, 0x10), 0);
        func_005D9660((u8 *)entry + 0xC);
        func_005D95CC(entry);
        func_0041A3B0(allocation);
    }
    _ZdlPv(object);
}
