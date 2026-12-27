#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(void *);
M2C_UNK tags_removeHandler();
void Puppet_destruct(void *);
void ***getSceneManager(void);
void SceneManager_remove();
void spriteLayers_delete();
void Layout_clear();
extern s32 D_00693CA8;
typedef struct { s128 a, b; } KeyCopy;
extern const KeyCopy D_006FC090;

/* Frees the radio screen with its pictures, the hero's figure and its own scene. */
void mgsCodecScreen_delete(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 var_s3;
    void **temp_a0_8;
    void **temp_a0_9;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_a0_5;
    void *temp_a0_6;
    void *temp_a0_7;
    void *temp_t7;
    void *var_s0;
    void *var_s1;
    void *var_s2;

    var_s1 = arg0;
    temp_a0 = M2C_FIELD(arg0, void **, 0x264);
    if (temp_a0 != NULL) {
        Layout_clear(temp_a0);
        var_s0 = M2C_FIELD(var_s1, void **, 0x264);
        if (var_s0 != NULL) {
            Layout_clear(var_s0);
            _ZdlPv(var_s0);
        }
    }
    temp_a0_2 = M2C_FIELD(var_s1, void **, 0x268);
    if (temp_a0_2 != NULL) {
        Layout_clear(temp_a0_2);
        var_s0 = M2C_FIELD(var_s1, void **, 0x268);
        if (var_s0 != NULL) {
            Layout_clear(var_s0);
            _ZdlPv(var_s0);
        }
    }
    temp_a0_3 = M2C_FIELD(var_s1, void **, 0x26C);
    if (temp_a0_3 != NULL) {
        Layout_clear(temp_a0_3);
        var_s0 = M2C_FIELD(var_s1, void **, 0x26C);
        if (var_s0 != NULL) {
            Layout_clear(var_s0);
            _ZdlPv(var_s0);
        }
    }
    temp_a0_4 = M2C_FIELD(var_s1, void **, 0x270);
    if (temp_a0_4 != NULL) {
        Layout_clear(temp_a0_4);
        var_s0 = M2C_FIELD(var_s1, void **, 0x270);
        if (var_s0 != NULL) {
            Layout_clear(var_s0);
            _ZdlPv(var_s0);
        }
    }
    temp_a0_5 = M2C_FIELD(var_s1, void **, 0x274);
    if (temp_a0_5 != NULL) {
        Layout_clear(temp_a0_5);
        var_s0 = M2C_FIELD(var_s1, void **, 0x274);
        if (var_s0 != NULL) {
            Layout_clear(var_s0);
            _ZdlPv(var_s0);
        }
    }
    temp_a0_6 = M2C_FIELD(var_s1, void **, 0x278);
    if (temp_a0_6 != NULL) {
        Layout_clear(temp_a0_6);
        var_s0 = M2C_FIELD(var_s1, void **, 0x278);
        if (var_s0 != NULL) {
            Layout_clear(var_s0);
            _ZdlPv(var_s0);
        }
    }
    temp_a0_7 = M2C_FIELD(var_s1, void **, 0x27C);
    if (temp_a0_7 != NULL) {
        Layout_clear(temp_a0_7);
        var_s0 = M2C_FIELD(var_s1, void **, 0x27C);
        var_s2 = var_s1;
        var_s3 = 2;
        if (var_s0 != NULL) {
            Layout_clear(var_s0);
            _ZdlPv(var_s0);
            var_s2 = var_s1;
            goto block_21;
        }
    } else {
block_21:
        var_s2 = var_s1;
        var_s3 = 2;
    }
    do {
        temp_t7 = M2C_FIELD(var_s2, void **, 0x280);
        if (temp_t7 != NULL) {
            Layout_clear(temp_t7);
            var_s0 = M2C_FIELD(var_s2, void **, 0x280);
            if (var_s0 != NULL) {
                Layout_clear(var_s0);
                _ZdlPv(var_s0);
            }
        }
        var_s3 -= 1;
        var_s2 += 4;
    } while (var_s3 >= 0);
    var_s0 = M2C_FIELD(var_s1, void **, 0x298);
    if (var_s0 != NULL) {
        Puppet_destruct(var_s0);
        _ZdlPv(var_s0);
    }
    *(KeyCopy *)sp = D_006FC090;
    SceneManager_remove(getSceneManager(), sp);
    if (M2C_FIELD(var_s1, s16 *, 0x29E) == 1) {
        spriteLayers_delete(4);
    }
    temp_a0_8 = M2C_FIELD(var_s1, void ***, 0x2C4);
    D_00693CA8 = 0;
    if (temp_a0_8 != NULL) {
        tags_removeHandler(temp_a0_8);
        temp_a0_9 = M2C_FIELD(var_s1, void ***, 0x2C4);
        if (temp_a0_9 != NULL) {
            M2C_FIELD(*temp_a0_9, void (**)(void **), 0x14)(temp_a0_9);
        }
    }
    _ZdlPv(var_s1);
}
