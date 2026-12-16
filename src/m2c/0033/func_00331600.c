#include "common.h"
#include "m2c_macros.h"

s32 func_0033159C(void *, s32);
void *func_0033A430(void *);
s32 func_003447B0(s32);
s32 func_003448CC(void *, s32, s128, s32);
void func_00349B2C(void *, const void *);
int func_00350988(void);
extern const char D_0070DE08[];

static inline void *Manager(void *self)
{
    return M2C_FIELD(M2C_FIELD(self, void **, 4), void **, 0x40);
}

s32 func_00331600(void *self)
{
    s32 blocked = func_00350988();
    s32 result = 0;
    if (!blocked) {
        s32 state = M2C_FIELD(M2C_FIELD(Manager(self), void **, 4), s32 *, 0x10);
        s32 mode;
        if (state != 1)
            mode = state == 2 ? 2 : 0;
        else
            mode = 1;
        result = 0;
        if (mode) {
            s32 index = func_003447B0(mode);
            if (index != -1) {
                void *list = M2C_FIELD(Manager(self), void **, 4);
                u8 *table = M2C_FIELD(list, u8 **, 0xC);
                u32 offset = M2C_FIELD(list, s32 *, 0x10) * 4;
                void *entry = *(void **)(table + offset);
                void *data = func_0033A430(M2C_FIELD(entry, void **, 4));
                if (func_003448CC(Manager(self), mode, M2C_FIELD(data, s128 *, 0x30), 0)) {
                    s32 type = 1;
                    if (index) type = 2;
                    s32 changed = func_0033159C(list, type);
                    if (changed)
                        func_00349B2C((u8 *)Manager(self) + 0x3D0, D_0070DE08);
                    result = changed;
                } else {
                    goto failed;
                }
            } else {
failed:
                result = 0;
            }
        }
    }
    return result;
}
