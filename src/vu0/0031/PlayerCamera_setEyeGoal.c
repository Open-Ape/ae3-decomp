#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
#include "game/movies/PlayerCamera.h"
void VectorTween_start(void *, s128, s32, f32);
typedef struct { s128 row[4]; } Matrix;
Matrix AngleTween_getMatrix(void *);
extern f32 game_pictureTime;
extern Entity *currentPlayer;
extern s128 D_00709420; /* "player" */
extern f32 easeLinear(f32);
extern const f32 D_007094A8;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline s128 EE_pcpyld(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyld((v2di)a, (v2di)b); }
static inline s128 EE_pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }
/* matching device: insert y from the general register. */
#define EE_pextlw(a,b) ({ register s128 r asm("t7"); __asm__("pextlw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
static inline s128 EE_ppacw(s128 a, s128 b) { return (s128)__builtin_mips5900_ppacw((v4si)a, (v4si)b); }
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vmadday_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 2, y); }
static inline s128 EE_vmaddaz_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 4, y); }
static inline s128 EE_vmaddw_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 8, y); }
static inline s128 EE_vmulax_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmulbc(15, x, y, 1, x); }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }
/* matching device: read the low vector word */
static inline s32 EE_wordx(s128 a) { register s32 r asm("t7"); __asm__("sll %0,%1,0" : "=r"(r) : "r"(a)); return r; }
/* Sets a goal for the eye at the configured distance behind the look-at point along the view direction, with separate
 * timing for height. */
void PlayerCamera_setEyeGoal(PlayerCamera *self) {
    Matrix matrix;
    f32 var_f21;
    s128 temp_s0_2;
    s128 temp_s0_3;
    s128 temp_vf2;
    s128 temp_vf2_2;
    PlayerPart *playerPart;
    s32 temp_s0;
    s32 var_t6;

    playerPart = currentPlayer->vtable->query(currentPlayer, D_00709420);
    temp_s0 = playerPart->vtable->action(playerPart) == 0x22;
    matrix = AngleTween_getMatrix(&self->unknown_220);
    var_t6 = 1;
    if (self->anchored == 0) {
        if (!(self->first_duration <= self->first)) {
            var_t6 = 0;
        }
        if ((var_t6 & 0xFF)) goto slower;
    }
    var_f21 = game_pictureTime;
    goto apply;
slower:
    var_f21 = M2C_FIELD(self, f32 *, 0x2B8);
    if (temp_s0) {
        /* matching device: hold the 10.0f literal address in t3. */
        register const f32 *p asm("t3") = &D_007094A8;
        asm("" : "+r"(p));
        var_f21 *= *p;
    }
apply: ;
    f32 zero = 0.0f;
    s128 xy, zw;
    /* matching device: keep the vertical offset in t7 for the first pack. */
    register s32 z asm("t7") = self->unknown_280;
    /* matching device: upper and lower word pairs for the local offset. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(zero), "r"(z));
    __asm__("ppacw %0,%1,%1" : "=r"(xy) : "r"(zero));
    temp_vf2 = EE_ppacw(zw, xy);
    temp_s0_2 = self->unknown_170;
    temp_vf2_2 = EE_vsub_xyzw(
        EE_qmtc2_ni(EE_pcpyld(
            EE_pcpyud(temp_s0_2, temp_s0_2),
            EE_pextlw(self->unknown_1AC, temp_s0_2))),
        EE_vmaddw_xyzw(
            EE_vmaddaz_xyzw(
                EE_vmadday_xyzw(
                    EE_vmulax_xyzw(matrix.row[0], temp_vf2),
                    matrix.row[1], temp_vf2),
                matrix.row[2], temp_vf2),
            matrix.row[3], temp_vf2));
    temp_s0_3 = EE_prot3w(EE_qmfc2_ni(temp_vf2_2));
    VectorTween_start(&self->unknown_A0, EE_qmfc2_ni(temp_vf2_2), (s32)&easeLinear, zero);
    *(f32 *)&self->unknown_E0 = zero;
    *(f32 *)&self->unknown_E4 = var_f21;
    *(f32 *)&self->unknown_F0 = (f32) self->originY;
    self->unknown_F4 = EE_wordx(temp_s0_3);
    *(f32 *)&self->unknown_E0 = EE_fminn(zero, var_f21);
    M2C_FIELD(self, f32 (**)(f32), 0xE8) = &easeLinear;
}
