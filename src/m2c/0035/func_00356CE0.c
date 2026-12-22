#include "common.h"

void **func_00352868(void *);
s32 func_00356BB4(void *, s32);

void func_00356CE0(void *object)
{
    s32 enabled;
    if (func_00352868(object) != NULL) {
        enabled = *((u8 *)object + 0x74) != 0;
    } else {
        enabled = 0;
    }
    func_00356BB4(object, enabled);
}
