#include "common.h"

#define NEXT(n) (*(u8 **)((n) + 0x40))
#define PREV(n) (*(u8 **)((n) + 0x44))

extern "C" void func_006060C8(void *list, u8 *n, u8 **head)
{
    u8 *next = NEXT(n);
    if (next == n) {
        *head = 0;
        return;
    }
    u8 *prev = PREV(n);
    if (*head == n) {
        *head = prev;
    }
    PREV(next) = PREV(n);
    NEXT(prev) = NEXT(n);
}
