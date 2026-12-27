#include "common.h"

extern s32 Exdbvar_map_getTypeName(void);
extern s32 configPool_findTable(void *a, s32 b);
extern u8 D_00714BE0[];
extern u8 D_0071CE30[];



/* matching device: an inlined lookup that keeps its result in a variable; the call stays a jal with its own epilogue, as in retail. */
static inline s32 find(void *name, s32 group) {
    s32 entry = configPool_findTable(name, group);
    return entry;
}

/* Finds the loaded table trap_config.exdb with the named settings for traps and other objects of a stage. */
s32 TrapConfig_getTable(void) {
    s32 entry = find(D_0071CE30, Exdbvar_map_getTypeName());
    return entry;
}
