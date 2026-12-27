#include "common.h"

void *_Znwj(u32);
void OrderMessage_construct(void *, s32, s32, s32, u8, s32);

/* Makes the order that sends a message to an object; the variant "message_b" waits while the same message is still
 * unread there. */
void *OrderMessage_create(s32 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4)
{
    void *entry = _Znwj(0xE0);
    OrderMessage_construct(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}
