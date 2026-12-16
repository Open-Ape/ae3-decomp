#include "common.h"
#include "m2c_macros.h"

s32 func_0035E404(const char *);
s32 func_0035E474(u32);
s32 func_0035E4AC(u32);
s32 func_0035E638(u32, s32);
s32 func_0035E678(u32, s32);
f32 func_003679A4(s32, f32);

extern void *D_006477E8;
extern s32 D_006981A8;

#define HANDLE(p) M2C_FIELD(p, s32 *, 0x48)

void func_00203244(const char *name)
{
    void *state = D_006477E8;
    s32 old = HANDLE(state);

    if (old >= 0) {
        func_0035E638(old, 1);
        func_0035E474(HANDLE(state));
        HANDLE(state) = -1;
    }
    if (name) {
        void *owner;
        s32 gain;
        f32 level = func_003679A4(D_006981A8, 1.0f);

        gain = (s32)(level * 100.0f);
        owner = D_006477E8;
        HANDLE(owner) = func_0035E404(name);
        func_0035E678(HANDLE(D_006477E8), gain);
        func_0035E4AC(HANDLE(D_006477E8));
        if ((u32)(M2C_FIELD(D_006477E8, s32 *, 4) - 6) < 2U) {
            s32 handle = HANDLE(D_006477E8);
            if (handle >= 0) {
                func_0035E678(handle, 0);
            }
        }
    }
}
