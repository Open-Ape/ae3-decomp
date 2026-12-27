#include "common.h"

typedef struct { s128 data[5]; } Message;
typedef struct { int (*method[7])(); } VTable;
typedef struct { VTable **obj; void *arg; } Entry;
typedef struct { Entry *entries; int count; u8 enabled; } List;
extern int isPlayer(void *);

// By-value parameters make the EE compiler copy the list and message before dispatch.
// The callback must return exactly 1. Expressing the test as XOR preserves the retail xori.
#define DEFINE_DISPATCH(name) \
int name(List list, void *ctx, Message msg) { \
    int found = 0; \
    int i; \
    if (list.enabled) { \
        for (i=0; i<list.count; ++i) { \
            VTable **obj = list.entries[i].obj; \
            if (((*obj)->method[6](obj, ctx, list.entries[i].arg, &msg) ^ 1) == 0 && isPlayer(obj)) \
                found = 1; \
        } \
    } \
    return found; \
}

DEFINE_DISPATCH(boss_PointTargets_hit)
DEFINE_DISPATCH(boss_LineTargets_hit)
DEFINE_DISPATCH(boss_SphereTargets_hit)
DEFINE_DISPATCH(boss_CapsuleTargets_hit)
