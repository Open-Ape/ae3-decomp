/* The eight-byte records appear to be names. Ignore trailing entries equal to the sentinel. */
#include "common.h"

typedef struct {
    u8 pad0[0x238];
    s32 doubled;
#ifdef VERSION_SCPS_15096
    u8 pad23C[0x328 - 0x23C];
    s32 enabled;
    u8 pad32C[0x46C - 0x32C];
#else
    s32 count;
    u8 pad240[0x350 - 0x240];
    s32 enabled;
    u8 pad354[0x530 - 0x354];
#endif
    char names[][8];
} NameList;

extern char D_00691FC0[];
extern s32 strcmp(const char *, const char *);

#ifdef VERSION_SCPS_15096
s32 func_0028E5E4(NameList *list)
{
    s32 i = 0;
    if (list->enabled) {
        i = 9;
        if (list->doubled)
            i = 19;
        for (; i >= 0; --i) {
            if (strcmp(list->names[i], D_00691FC0) != 0)
                break;
        }
        ++i;
    }
    return i;
}
#else
s32 func_0028E5E4(NameList *list)
{
    s32 i = 0;
    if (list->enabled) {
        /* matching device: share the count load in the branch delay slot. */
        register s32 count asm("t7");
        if (list->doubled)
            goto twice;
        count = list->count;
scan:
        for (i = count - 1; i >= 0; i--) {
            if (strcmp(list->names[i], D_00691FC0) != 0)
                break;
        }
        i++;
        goto done;

twice:
        count = list->count * 2;
        goto scan;
    }
done:
    return i;
}
#endif
