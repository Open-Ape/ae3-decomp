#include "common.h"
#include "m2c_macros.h"
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
static inline s128 EE_pcpyld(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyld((v2di)a, (v2di)b); }
static inline s128 EE_pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }
/* matching device: accept scalar low lanes without widening to TI. */
#define EE_pextlw(x, y) __extension__ ({ s128 _out; __asm__("pextlw %0,%1,%2" : "=r"(_out) : "r"(x), "r"(y)); _out; })
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }

void func_00165578(void *, const void *, s128);
int func_0018B5E8(void *, int);
void func_00276234(void *, s128 *);
void func_0027651C(void *, s32);
void func_00276F68(void *, s32, u32, u8);
extern f32 D_00635488;
typedef struct { s128 a, b; } Name;
extern Name D_006D53C0;
extern M2C_UNK D_007351E0;

/* matching device: extract a vector low word. */
static inline s32 LaneX(s128 v) { s32 w; __asm__("sll %0,%1,0" : "=r"(w) : "r"(v)); return w; }

static inline f32 AsFloat(u32 w) { union { u32 w; f32 f; } v; v.w = w; return v.f; }

s32 func_001B3194(void *self, void *context) {
    /* matching device: align the local storage. */ u8 handle[0x10] __attribute__((aligned(16)));
    Name key;
    /* matching device: keep the second stack copy of the effect name. */
    Name local;
    s128 position;
    f32 remaining;
    f32 timer;
    f32 heightLeft;
    /* matching device: hold the original packed position in t7. */
    register s128 source asm("t7");

    timer = M2C_FIELD(self, f32 *, 0x10);
    if (timer > 0.0f) {
        remaining = timer - D_00635488;
        M2C_FIELD(self, f32 *, 0x10) = remaining;
        if (remaining < 0.0f) {
            M2C_FIELD(self, f32 *, 0x10) = 0.0f;
            func_0027651C(M2C_FIELD(self, void **, 4), 1);
            goto update_height;
        }
    } else {
update_height:
        heightLeft = M2C_FIELD(self, f32 *, 0xC) - (M2C_FIELD(self, f32 *, 8) * D_00635488);
        M2C_FIELD(self, f32 *, 0xC) = heightLeft;
        if (heightLeft < 0.0f) {
            M2C_FIELD(self, f32 *, 0xC) = 0.0f;
        }
        source = M2C_FIELD(self, s128 *, 0x20);
        s128 upper = EE_pcpyud(source, source);
        s128 y = EE_prot3w(source);
        s32 word = LaneX(y);
        /* matching device: constrain live values together. */
        __asm__("" : "+r"(y), "+r"(word));
        /* matching device: leave f1 available for the extracted Y lane. */
        register f32 height asm("$f0");
        /* matching device: load the clamped height independently of the lane extraction. */
        __asm__("lwc1 %0,%1" : "=f"(height) : "m"(M2C_FIELD(self, f32 *, 0xC)));
        f32 val = AsFloat(word) - height;
        s128 lower = EE_pextlw(val, source);
        position = EE_pcpyld(upper, lower);
        func_00276234(M2C_FIELD(self, void **, 4), &position);
        if (M2C_FIELD(self, f32 *, 0xC) == 0.0f) {
            key.a = D_006D53C0.a;
            local.a = D_006D53C0.a;
            local.b = D_006D53C0.b;
            /* matching device: schedule the parallel key copies. */
            __asm__("sq %1,%0" : "=m"(key.b) : "r"(D_006D53C0.b), "r"(D_006D53C0.a));

            func_00165578(handle, &key, M2C_FIELD(M2C_FIELD(self, void **, 4), s128 *, 0x40));
            func_00276F68(M2C_FIELD(self, void **, 4), (s32)&D_007351E0, 0, 0);
            func_0018B5E8(context, 2);
        }
    }
    return 0;
}
