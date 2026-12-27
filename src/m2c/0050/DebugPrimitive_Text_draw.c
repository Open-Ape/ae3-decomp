#include "common.h"
#include "m2c_macros.h"

M2C_UNK *debugText_get(void);
void DebugText_setColor(void *, s32);
void DebugText_moveTo(void *, s32, s32);
void DebugText_setDepth(void *, s32);
void DebugText_print(s32, ...);
void debugDraw_projectToFixedPoint(void *, const void *, const void *);
void debugDraw_project(void *, const void *, const void *);
s32 debugDraw_isAnyPointClipped(const void *, const void *, s32);
extern M2C_UNK D_00649310;
extern M2C_UNK D_00649350;
extern s32 pictureHeight;
extern M2C_UNK D_006EAEC0;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
static inline s128 EE_pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }
/* matching device: read the low vector word */
static inline f32 EE_floatx(s128 a) { f32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(a)); return r; }
/* matching device: read the low vector word */
static inline s32 EE_wordx(s128 a) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(a)); return r; }
/* Prints its text at the point of the screen where its place in the world appears; nothing if that lies outside of the
 * view. */
s32 DebugPrimitive_Text_draw(void *arg0, s32 arg1) {
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 temp_s0;
    char *temp_s2;
    s32 temp_t6;
    M2C_UNK *temp_v0;
    /* matching device: extract the depth in the second argument register. */
    register s32 var_a1 asm("a1");

    temp_s2 = arg0 + 0x10;
    if (debugDraw_isAnyPointClipped(&D_00649350, temp_s2, 1) == 0) {
        temp_s0 = 0x800 - ((s32) pictureHeight / 2);
        debugDraw_project(sp, &D_00649310, temp_s2);
        temp_v0 = debugText_get();
        DebugText_setColor(temp_v0, -1);
        DebugText_moveTo(temp_v0, (s32) EE_floatx(M2C_FIELD(sp, s128 *, 0x0)) - 0x700, (s32) EE_floatx(EE_prot3w(M2C_FIELD(sp, s128 *, 0x0))) - temp_s0);
        temp_t6 = M2C_FIELD(arg0, s32 *, 0x28);
        if (temp_t6 == -1) {
            debugDraw_projectToFixedPoint(sp, &D_00649310, temp_s2);
            var_a1 = EE_wordx(EE_pcpyud(M2C_FIELD(sp, s128 *, 0x0), 0));
        } else {
            var_a1 = temp_t6;
        }
        DebugText_setDepth(temp_v0, var_a1);
        DebugText_print((s32)temp_v0, &D_006EAEC0, M2C_FIELD(arg0, s32 *, 0x20));
    }
    return arg1;
}
