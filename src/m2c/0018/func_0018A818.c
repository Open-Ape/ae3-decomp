#include "common.h"

extern s32 func_001D2188(void);
extern s32 func_00246F88(void *a, s32 b);
extern u8 D_00714BE0[];
extern s32 func_001BDE28(void);
extern u8 D_006D0890[];



/* matching device: an inlined lookup that keeps its result in a variable; the call stays a jal with its own epilogue, as in retail. */
static inline s32 find(void *name, s32 group) {
    s32 entry = func_00246F88(name, group);
    return entry;
}

s32 func_0018A818(void) {
    s32 entry = find(D_006D0890, func_001BDE28());
    return entry;
}
