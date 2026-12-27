#include "common.h"

extern s32 Exdbvar_map_getTypeName(void);
extern s32 configPool_findTable(void *a, s32 b);
extern u8 D_00714BE0[];
extern s32 ExdbAnimAttribute_getTypeName(void);
extern u8 D_006D0890[];



/* matching device: an inlined lookup that keeps its result in a variable; the call stays a jal with its own epilogue, as in retail. */
static inline s32 find(void *name, s32 group) {
    s32 entry = configPool_findTable(name, group);
    return entry;
}

/* Gets the shared animation attribute table for an enemy model. */
s32 enemy_System_getAnimAttributeTable(void) {
    s32 entry = find(D_006D0890, ExdbAnimAttribute_getTypeName());
    return entry;
}
