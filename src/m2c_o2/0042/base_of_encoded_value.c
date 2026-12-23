#include "common.h"

/* unwind-pe.h base_of_encoded_value */
extern u32 _Unwind_GetTextRelBase(void *context);
extern u32 _Unwind_GetDataRelBase(void *context);
extern u32 _Unwind_GetRegionStart(void *context);
extern void func_00428B28(void) __attribute__((noreturn));


 /* abort */

u32 base_of_encoded_value(u8 encoding, void *context)
{
    if (encoding == 0xFF)
        return 0;

    switch (encoding & 0x70) {
    case 0x00:
    case 0x10:
    case 0x50:
        return 0;
    case 0x20:
        return _Unwind_GetTextRelBase(context);
    case 0x30:
        return _Unwind_GetDataRelBase(context);
    case 0x40:
        return _Unwind_GetRegionStart(context);
    }
    func_00428B28();
}
