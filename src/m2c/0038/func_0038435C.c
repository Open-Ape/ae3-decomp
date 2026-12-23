#include "common.h"

extern s32 func_001D2188(void);
extern s32 func_00246F88(void *a, s32 b);
extern u8 D_00714BE0[];
extern u8 D_0071CE30[];



/* matching device: an inlined lookup that keeps its result in a variable; the call stays a jal with its own epilogue, as in retail. */
static inline s32 find(void *name, s32 group) {
    s32 entry = func_00246F88(name, group);
    return entry;
}

s32 func_0038435C(void) {
    s32 entry = find(D_0071CE30, func_001D2188());
    return entry;
}
