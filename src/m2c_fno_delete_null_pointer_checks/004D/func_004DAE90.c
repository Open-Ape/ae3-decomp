#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

extern void _ZdlPv(void *);
extern void *_Znwj(u32);
M2C_UNK func_0020BC3C(void *, s32, f32);
M2C_UNK func_0025F5DC(void *, s32);
extern void func_0026CCF0(f32);
extern void func_0026CF50(f32);
extern int func_003216BC(void);
extern void *func_0038AA78(void *, s32);
extern s128 func_0044C3C8(s128, f32);
M2C_UNK func_004DBFD0(void *);
extern f32 D_00635488;
extern M2C_UNK D_00699D38;

/* The two quadwords are tested together like a name. */
static inline u8 emptyName(void *self) {
    return EQ128_ZERO(M2C_FIELD(self, s128 *, 0x80)) && EQ128_ZERO(M2C_FIELD(self, s128 *, 0x90));
}

static inline void finish(void *self) {
    void *target;

    if (M2C_FIELD(self, u8 *, 0xF0) != 0) {
        target = (void *)func_003216BC();
        if (target != NULL) {
            M2C_FIELD(target, s128 *, 0x30) = func_0044C3C8(M2C_FIELD(M2C_FIELD(self, void **, 0x4C), s128 *, 0x30), 1.0f);
            M2C_FIELD(target, s128 *, 0x40) = func_0044C3C8(M2C_FIELD(M2C_FIELD(self, void **, 0x4C), s128 *, 0x40), 1.0f);
            M2C_FIELD(target, s128 *, 0x70) = func_0044C3C8(M2C_FIELD(M2C_FIELD(self, void **, 0x4C), s128 *, 0x70), 0.0f);
            M2C_FIELD(target, s128 *, 0x60) = func_0044C3C8(M2C_FIELD(M2C_FIELD(self, void **, 0x4C), s128 *, 0x60), 0.0f);
        }
    }
    func_0020BC3C((void *)func_003216BC(), 0, M2C_FIELD(self, f32 *, 0xE0));
}

s32 func_004DAE90(void *self) {
    f32 threshold;
    f32 previous;
    s32 next;
    u8 empty;
    s32 active;
    void ***handle;
    void **item;
    void **current;
    void **finished;
    void **remaining;

    empty = emptyName(self);
    active = 0;
    if ((empty == 0) && (M2C_FIELD(self, u8 *, 0x48) != 0)) {
        if (M2C_FIELD(self, f32 *, 0x44) > 1.0f &&
            M2C_FIELD(self, u8 *, 0xE9) != 0 &&
            (s32)func_0038AA78(&D_00699D38, 0) == 9) {
            finish(self);
            return 0;
        }

        previous = M2C_FIELD(self, f32 *, 0x44);
        M2C_FIELD(self, f32 *, 0x44) = (f32) (previous + D_00635488);
        handle = _Znwj(4);
        func_0025F5DC(handle, M2C_FIELD(((M2C_FIELD(self, s32 *, 0) * 4) + self), s32 *, 4));
        item = *handle;
        threshold = M2C_FIELD(*item, f32 (**)(void **), 0x18)(item) - 0.3f;
        if ((previous < threshold) && (threshold <= M2C_FIELD(self, f32 *, 0x44)) && (M2C_FIELD(self, u8 *, 0xE8) != 0)) {
            func_0026CCF0(0.3f);
        }
        current = *handle;
        if (M2C_FIELD(*current, f32 (**)(void **), 0x18)(current) < M2C_FIELD(self, f32 *, 0x44)) {
            next = M2C_FIELD(self, s32 *, 0) + 1;
            M2C_FIELD(self, s32 *, 0) = next;
            if (next >= 0x10 || M2C_FIELD(self, s32 *, 4 + next * 4) == -1) {
                finish(self);
                finished = *handle;
                if (finished != NULL) {
                    M2C_FIELD(*finished, void (**)(void **), 4)(finished);
                }
                _ZdlPv(handle);
                return 0;
            }
            M2C_FIELD(self, f32 *, 0x44) = 0.0f;
            if (M2C_FIELD(self, u8 *, 0xE8) != 0) {
                func_0026CF50(0.3f);
            }
        }

        /* matching device: -fno-delete-null-pointer-checks keeps the second cleanup guard. */
        if (handle != NULL) {
            remaining = *handle;
            if (remaining != NULL) {
                M2C_FIELD(*remaining, void (**)(void **), 4)(remaining);
            }
            _ZdlPv(handle);
        }
        func_004DBFD0(self);
        active = 1;
    }
    return active;
}
