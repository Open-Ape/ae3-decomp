/* The 32-byte Name is passed indirectly. The lookup and queue insertion reuse the same temporary. */
#include "common.h"

typedef struct { s128 a, b; } Name;
extern void *D_00697D4C;
u8 func_00366C58(void);
_Bool func_00366D68(Name *);
s32 func_003705AC(void);
void func_00366BF4(Name *);
s32 func_0035B258(void *, const Name *, s128, s32, u8, u8, f32);

s32 func_0036252C(const Name *name, s128 pos, s32 arg2, s32 arg3,
                  u8 arg4, s32 arg5, u8 arg6, f32 volume) {
    Name tmp;
    if (func_00366C58() || (tmp = *name, func_00366D68(&tmp))) {
        return func_003705AC();
    } else {
        tmp = *name;
        func_00366BF4(&tmp);
        Name copy = *name;
        return func_0035B258(D_00697D4C, &copy, pos, arg5, arg4, arg6, volume);
    }
}
