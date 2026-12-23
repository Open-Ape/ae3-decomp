#include "common.h"

void Octaword_fromText(void *, const char *);
s32 MessagePipe_take(s32, const s128 *);

s32 MessagePipe_takeText(s32 obj, const char *str)
{
    s128 name[2];
    Octaword_fromText(name, str);
    return MessagePipe_take(obj, name);
}
