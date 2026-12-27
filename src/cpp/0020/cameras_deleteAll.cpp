#include "common.h"

extern s32 D_00647A78;
extern void *D_00647A84;
typedef struct {
    u128 a, b;
} Pair20B;

extern Pair20B D_00647A90;
struct T;
struct Iter { T **cur; };
struct DeleteObject {};
extern "C" DeleteObject CameraVector_deleteAll(Iter, Iter, DeleteObject);
extern "C" void *memmove(void *, const void *, u32);

/* Deletes all cameras and forgets the current and the previous one; called when a stage scene restarts or ends. */
extern "C" void cameras_deleteAll(void)
{
    s32 temp_s0;
    s8 *new_var;
    s32 temp_s2;
    Pair20B z;
    new_var = (s8 *)(&D_00647A78);
    Iter first = { *(T ***)(new_var + 0) };
    Iter last = { *(T ***)(new_var + 4) };
    CameraVector_deleteAll(first, last, DeleteObject());
    temp_s2 = *((s32 *)(new_var + 0));
    temp_s0 = *((s32 *)(new_var + 4));
    memmove((void *)temp_s2, (void *)temp_s0, 0);
    *((s32 *)(new_var + 4)) = (s32)((*((s32 *)(new_var + 4))) - ((((s32)(temp_s0 - temp_s2)) >> 2) * 4));
    D_00647A84 = 0;
    z.a = 0;
    z.b = 0;
    D_00647A90 = z;
}
