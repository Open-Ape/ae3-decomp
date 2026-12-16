#include "common.h"
#include "m2c_macros.h"

void func_0010CD14(void *);
s32 func_0010F760(u8 *);
f32 func_0010F78C(void *, s32);
s32 strcmp(const char *, const char *);
extern const char D_006BB680[], D_006BB688[], D_006BB690[], D_006BB6D0[];
extern f32 D_0072C6EC;
extern const f32 D_006BC250[6];

void func_0045CD38(void *self)
{
    u32 i;
    const char *current = (const char *)func_0010F760(M2C_FIELD(self, u8 **, 0xE0));
    f32 now = func_0010F78C(M2C_FIELD(self, void **, 0xE0), 0);
    f32 times[6];
    f32 dt = now - D_0072C6EC;
    __builtin_memcpy(times, D_006BC250, sizeof(times));
    if (dt < 0.0f || dt > 2.0f * M2C_FIELD(self, f32 *, 0x120)) {
        D_0072C6EC = now;
        return;
    }
    for (i = 0; i < 6; ++i) {
        if (D_0072C6EC <= times[i] && times[i] < now) {
            switch (i) {
            case 0:
            case 1:
                if (!strcmp(D_006BB680, current))
                    func_0010CD14(self + 0xBF0);
                break;
            case 2:
                if (!strcmp(D_006BB690, current))
                    func_0010CD14(self + 0xBF0);
                break;
            case 3:
            case 4:
                if (!strcmp(D_006BB688, current))
                    func_0010CD14(self + 0xBF0);
                break;
            case 5:
                if (!strcmp(D_006BB6D0, current))
                    func_0010CD14(self + 0xBF0);
                break;
            default: continue;
            }
        }
    }
    D_0072C6EC = now;
}
