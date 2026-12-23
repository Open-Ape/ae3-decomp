#include "common.h"
typedef struct Node Node;
Node *func_003B8CC8(s32 a, s32 b, s32 c);
Node *func_003B8A98(s32 a, s32 b, s32 c);
Node *func_003B8FE0(s32 a, s32 b, s32 c, u32 d)
{
    Node *list;
    if (d < 0x20) {
        list = func_003B8CC8(a, b, c);
    } else {
        list = func_003B8A98(a, b, c);
    }
    return list;
}
