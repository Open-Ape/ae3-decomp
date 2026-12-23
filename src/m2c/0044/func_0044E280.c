#include "common.h"

extern void (*D_006A3568)(void);
s32 func_00415780(void);
s32 func_00101584(s32);

void *func_0044E280(s32 bytes) {
    void *result;
    do {
        void (*handler)(void) = D_006A3568;
        if (handler == NULL)
            func_00415780();
        handler();
        result = (void *)func_00101584(bytes);
    } while (!result);
    return result;
}
