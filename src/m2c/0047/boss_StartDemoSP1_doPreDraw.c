#include "common.h"
#include "m2c_macros.h"

void func_00105710();
u128 func_0010764C();
s32 func_00107898();
void func_0010D0CC();
int func_0010F894();
u8 func_0026B160();
s32 *func_0028A31C();
s32 func_0028A508();
void Octaword_fromText();
int sprintf(char *, const char *, ...);
extern char D_006C0850;
extern char D_006C0AD0;
extern char D_006C0AF0;
extern char D_006C0C60;
extern char D_006C0C78;

static inline f32 WordFloat(s32 x) { union { s32 i; f32 f; } u; u.i = x; return u.f; }
typedef int v4si __attribute__((vector_size(16)));
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }
/* matching device: read the low vector word */
static inline s32 EE_wordx(s128 a) { s32 r; __asm__("sll %0,%1,0" : "=&r"(r) : "r"(a)); return r; }
void boss_StartDemoSP1_doPreDraw(void *arg0) {
    /* matching device: align the temporary buffer for vector data. */
    char sp[0x80] __attribute__((aligned(16)));
    void *temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_t7;

    temp_s0 = arg0 + 0x190;
    s32 *second = (s32 *)((u8 *)arg0 + 0x128);
    if (M2C_FIELD(arg0, s32 *, 0x124) != 0) {
        sprintf(sp, &D_006C0C78, (s32) (WordFloat(EE_wordx(EE_prot3w(func_0010764C(temp_s0, func_00107898(temp_s0, &D_006C0C60))))) + 0.5f));
        temp_s2 = func_0028A508(func_0028A31C(), &D_006C0AD0);
        temp_s1 = func_0028A508(func_0028A31C(), sp);
        temp_s0_2 = func_0010F894(M2C_FIELD(arg0, s32 *, 0x124));
        Octaword_fromText((sp + 0x20), &D_006C0AF0);
        func_0026B160(temp_s0_2, temp_s2, temp_s1, (sp + 0x20), 0);
    }
    temp_t7 = *second;
    if (temp_t7 != 0) {
        func_00105710((sp + 0x40), func_0010F894(temp_t7), &D_006C0850);
        func_0010D0CC(arg0 + 0x1D0, (sp + 0x40));
    }
}
