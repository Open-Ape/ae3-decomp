/* matching device: -fforce-addr for the stack output arguments */
#include "common.h"

s32 *func_0028A31C(void);
void func_0028A554(s32 *, s32, s32 *, s32 *);
void func_0031A600(s32, s32, s32, s32, s32, s32, s32, s32, u8);

void func_0031A7D8(s32 id, s32 x, s32 y, s32 a, s32 b, s32 c, u8 flags)
{
    s32 width, height;
    s32 *manager = func_0028A31C();
    func_0028A554(manager, id, &width, &height);
    func_0031A600(id, x, y, width << 4, height << 4, a, b, c, flags);
}
