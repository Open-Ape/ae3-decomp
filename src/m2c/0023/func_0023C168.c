#include "common.h"

typedef struct { u128 a, b; } Name;

extern s32 func_0023D528(void *, const Name *);

s32 func_0023C168(void *self, const Name *name)
{
    return func_0023D528((u8 *)self + 0xC0, name);
}
