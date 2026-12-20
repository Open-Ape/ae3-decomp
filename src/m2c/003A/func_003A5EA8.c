#include "common.h"

/* The lookup copies two quadwords for each type before caching its result. */
typedef struct { u128 a, b; } Name;
typedef struct { u8 pad[0x58]; s32 type; u8 gap[0x2A4]; void *cached; } Object;

extern Name D_0071FD90, D_0071FDB0, D_0071FDD0, D_0071FDF0, D_0071FE10;
void *func_001D2814(void);
void *func_00246F88(const Name *, void *);
void *func_001D27D0(void *, const Name *);

void *func_003A5EA8(Object *p)
{
    void *result;
    if (p->cached)
        return p->cached;

    void *owner = func_00246F88(&D_0071FE10, func_001D2814());
    Name name;
    result = 0;
    switch (p->type) {
    case 0:
        name = D_0071FD90;
        result = func_001D27D0(owner, &name);
        break;
    case 1:
        name = D_0071FDD0;
        result = func_001D27D0(owner, &name);
        break;
    case 2:
        name = D_0071FDB0;
        result = func_001D27D0(owner, &name);
        break;
    case 3:
        name = D_0071FDF0;
        result = func_001D27D0(owner, &name);
        break;
    }
    p->cached = result;
    return result;
}
