#include "common.h"

/* unwind-pe.h base_of_encoded_value_unwind */
extern u32 _Unwind_GetTextRelBase(void *context);
extern u32 _Unwind_GetDataRelBase(void *context);
extern u32 _Unwind_GetRegionStart(void *context);
extern void abort(void) __attribute__((noreturn)); /* Selects the text, data or function base needed to decode an exception table pointer, returning zero when no separate
 * base is needed. */
/* abort */

u32 base_of_encoded_value_lsda(u8 encoding, void *context)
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
    abort();
}
