#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));

void DbgDraw_construct(M2C_UNK *);
void DbgDraw_addMarker(M2C_UNK *, v4si, v4si, f32);
void DbgDraw_setDepthWrite(M2C_UNK *, M2C_UNK);
void DbgDraw_setDepthTest(M2C_UNK *, M2C_UNK);
extern u8 preference_hideAll;
extern u8 preference_enemy_debug;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;

/* Advances one frame, notifies the listener on overrun and marks the destination when enemy debugging is visible. */
/* matching device: keep the epilogue after the last call by disabling sibling calls. */
void enemyAttack_advancePathFrame(void *arg0) {
    void (***temp_t7)(void *, void *);
    f32 temp_f0;
    f32 temp_f2;
    s32 var_t6;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x78) + 1.0f;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x7C);
    M2C_FIELD(arg0, f32 *, 0x78) = temp_f0;
    if (temp_f2 < temp_f0) {
        M2C_FIELD(arg0, f32 *, 0x78) = temp_f2;
        temp_t7 = M2C_FIELD(arg0, void (****)(void *, void *), 0x80);
        if (temp_t7 != NULL) {
            (**temp_t7)(temp_t7, arg0);
        }
    }
    var_t6 = 0;
    if (preference_enemy_debug != 0) {
        var_t6 = preference_hideAll == 0;
    }
    if (var_t6 & 0xFF) {
        if (D_0072C6C8 == 0) {
            DbgDraw_construct(&D_0072C6E0);
            D_0072C6C8 = 1;
        }
        DbgDraw_setDepthWrite(&D_0072C6E0, 1);
        DbgDraw_setDepthTest(&D_0072C6E0, 1);
        v4si x, y;
        /* matching device: pack the low scalar words for the first pair. */
        asm("ppacw %0,%1,%2" : "=r"(y) : "r"(0.0f), "r"(1.0f));
        /* matching device: pack the second pair separately before interleaving. */
        asm("ppacw %0,%1,%2" : "=r"(x) : "r"(1.0f), "r"(0.0f));
        DbgDraw_addMarker(&D_0072C6E0, M2C_FIELD(arg0, v4si *, 0x10),
                      __builtin_mips5900_ppacw(x, y), 1.0f);
    }
}
