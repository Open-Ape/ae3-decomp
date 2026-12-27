#include "common.h"
#include "m2c_macros.h"

M2C_UNK MonkeyPacks_release();
void sceneCollision_deleteAll();
void *** getSceneManager();
void SceneManager_remove();
M2C_UNK ApeFistGameMain_showNames();
typedef struct { u128 a, b; } Name;
extern Name D_00702050;

/* Takes the present arena and the ape models away before another arena is loaded; a number other than -1 also sets the
 * arena to load next. */
void ApeFistGameMain_unloadArena(void *arg0, s32 arg1) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 var_s1;
    void *var_s0;

    if (((M2C_FIELD(arg0, s32 *, 0xD3C) ^ M2C_FIELD(arg0, s32 *, 0xD40)) | ~arg1) != 0) {
        var_s0 = arg0;
        ApeFistGameMain_showNames(arg0, 0);
        /* matching device: extend the lifetime of var_s0 across adjacent operations. */
        __asm__ volatile("" : : "r"(var_s0));
        var_s1 = 1;
        do {
            if (M2C_FIELD(var_s0, s32 *, 0xCA8) != 0) {
                MonkeyPacks_release(M2C_FIELD(arg0, s32 *, 0xCC0), M2C_FIELD(var_s0, s32 *, 0xCA0));
                M2C_FIELD(var_s0, s32 *, 0xCA8) = 0;
            }
            var_s1 -= 1;
            var_s0 += 4;
        } while (var_s1 >= 0);
        if (arg1 != -1) {
            M2C_FIELD(arg0, s32 *, 0xD3C) = arg1;
        }
        sceneCollision_deleteAll();
        *(Name *)sp = D_00702050;
        SceneManager_remove(getSceneManager(), sp);
    }
}
