#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

extern void _ZdlPv(void *);
extern void *_Znwj(u32);
M2C_UNK cameras_change(void *, s32, f32);
M2C_UNK I3dMotionHandle_construct(void *, s32);
extern void screenFade_toBlack(f32);
extern void screenFade_fromLast(f32);
extern int playerCamera_find(void);
extern void *MenuKeys_get(void *, s32);
extern s128 simd_withW(s128, f32);
M2C_UNK DemoCameraPlayer_moveCamera(void *);
extern f32 game_pictureTime;
extern M2C_UNK menuKeys;

/* The two quadwords are tested together like a name. */
static inline u8 emptyLongName(void *self) {
    return emptyName(M2C_FIELD(self, s128 *, 0x80)) && emptyName(M2C_FIELD(self, s128 *, 0x90));
}

static inline void finish(void *self) {
    void *target;

    if (M2C_FIELD(self, u8 *, 0xF0) != 0) {
        target = (void *)playerCamera_find();
        if (target != NULL) {
            M2C_FIELD(target, s128 *, 0x30) = simd_withW(M2C_FIELD(M2C_FIELD(self, void **, 0x4C), s128 *, 0x30), 1.0f);
            M2C_FIELD(target, s128 *, 0x40) = simd_withW(M2C_FIELD(M2C_FIELD(self, void **, 0x4C), s128 *, 0x40), 1.0f);
            M2C_FIELD(target, s128 *, 0x70) = simd_withW(M2C_FIELD(M2C_FIELD(self, void **, 0x4C), s128 *, 0x70), 0.0f);
            M2C_FIELD(target, s128 *, 0x60) = simd_withW(M2C_FIELD(M2C_FIELD(self, void **, 0x4C), s128 *, 0x60), 0.0f);
        }
    }
    cameras_change((void *)playerCamera_find(), 0, M2C_FIELD(self, f32 *, 0xE0));
}

/* Plays the camera motions one after another, with fades if wanted; START may skip after one second; returns 0 when
 * all are over. */
s32 DemoCameraPlayer_update(void *self) {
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

    empty = emptyLongName(self);
    active = 0;
    if ((empty == 0) && (M2C_FIELD(self, u8 *, 0x48) != 0)) {
        if (M2C_FIELD(self, f32 *, 0x44) > 1.0f &&
            M2C_FIELD(self, u8 *, 0xE9) != 0 &&
            (s32)MenuKeys_get(&menuKeys, 0) == 9) {
            finish(self);
            return 0;
        }

        previous = M2C_FIELD(self, f32 *, 0x44);
        M2C_FIELD(self, f32 *, 0x44) = (f32) (previous + game_pictureTime);
        handle = _Znwj(4);
        I3dMotionHandle_construct(handle, M2C_FIELD(((M2C_FIELD(self, s32 *, 0) * 4) + self), s32 *, 4));
        item = *handle;
        threshold = M2C_FIELD(*item, f32 (**)(void **), 0x18)(item) - 0.3f;
        if ((previous < threshold) && (threshold <= M2C_FIELD(self, f32 *, 0x44)) && (M2C_FIELD(self, u8 *, 0xE8) != 0)) {
            screenFade_toBlack(0.3f);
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
                screenFade_fromLast(0.3f);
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
        DemoCameraPlayer_moveCamera(self);
        active = 1;
    }
    return active;
}
