#include "common.h"

typedef struct {
    s32 *begin;
    s32 *end;
} Vec_0020BAAC;

extern Vec_0020BAAC D_00647A78;

/* Camera with the given number in the list, or 0 if there is none; used by the debug menu of the cameras. */
s32 cameras_get(s32 i)
{
    u8 *e;

    if (i < 0 || (u32)i >= (u32)(D_00647A78.end - D_00647A78.begin)) {
        return 0;
    }
    e = (u8 *)D_00647A78.begin + i * 4;
    return *(s32 *)e;
}
