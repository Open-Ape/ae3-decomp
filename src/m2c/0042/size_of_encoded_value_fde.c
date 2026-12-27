#include "common.h"

extern void abort(void) __attribute__((noreturn));




/* Returns the size in bytes of a pointer in exception tables; copy for the search of frame descriptions. */
u32 size_of_encoded_value_fde(u8 encoding)
{
    if (encoding == 0xFF)
        return 0;

    switch (encoding & 7) {
    case 0:
        return 4;
    case 2:
        return 2;
    case 3:
        return 4;
    case 4:
        return 8;
    }
    abort();
}
