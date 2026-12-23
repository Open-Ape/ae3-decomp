#include "common.h"

extern void func_00428B28(void) __attribute__((noreturn));




u32 size_of_encoded_value_00426E38(u8 encoding)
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
    func_00428B28();
}
