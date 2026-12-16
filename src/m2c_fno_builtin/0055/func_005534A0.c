/* matching device: -fno-builtin preserves the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"

void *func_00207F78(void);
void func_0035AB88(void *, const char *);
s32 func_0035E404(const char *);
s32 func_0035E474(u32);
s32 func_0035E4AC(u32);
s32 func_0035E5FC(u32, s32);
s32 func_0035E638(u32, s32);
s32 func_0035E678(u32, s32);
f32 func_00367E20(s32, f32);
const char *func_005535B4(void *, void *, s32);
s32 strcmp(const char *, const char *);
extern s32 D_006981A8;

void func_005534A0(void *self, s32 index) {
    /* matching device: align both Name buffers for quadword copies. */
    u8 sp[0x40] __attribute__((aligned(16)));
    const char *name;
    s32 prev;
    s32 handle;
    void *source;

    source = func_00207F78();
    *(s128 *)sp = *(s128 *)source;
    *(s128 *)(sp + 16) = *(s128 *)(source + 16);
    name = func_005535B4(self, sp, index);
    if ((name != NULL) && (strcmp(self + 0x10, name) != 0)) {
        prev = M2C_FIELD(self, s32 *, 0x30);
        if (prev != -1) {
            func_0035E638(prev, 1);
            func_0035E474(M2C_FIELD(self, s32 *, 0x30));
            M2C_FIELD(self, s32 *, 0x30) = -1;
        }
        handle = func_0035E404(name);
        M2C_FIELD(self, s32 *, 0x30) = handle;
        if (handle != -1) {
            func_0035E4AC(handle);
            func_0035E678(M2C_FIELD(self, s32 *, 0x30), (s32) (func_00367E20(D_006981A8, 1.0f) * 100.0f));
            func_0035E5FC(M2C_FIELD(self, s32 *, 0x30), 1);
            func_0035AB88((sp + 0x20), name);
            M2C_FIELD(self, s128 *, 0x10) = M2C_FIELD(sp, s128 *, 0x20);
            M2C_FIELD(self, s128 *, 0x20) = M2C_FIELD(sp, s128 *, 0x30);
        }
    }
}
