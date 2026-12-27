#include "common.h"
#include "m2c_macros.h"
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
static inline s128 EE_pcpyld(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyld((v2di)a, (v2di)b); }
static inline s128 EE_pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }
/* matching device: accept scalar low lanes without widening to TI. */
#define EE_pextlw(x, y) __extension__ ({ s128 _out; __asm__("pextlw %0,%1,%2" : "=r"(_out) : "r"(x), "r"(y)); _out; })
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }

int enemy_ActionMachine_dispatch();
void Puppet_setPosition(void *, s128 *);
void Puppet_show(void *, s32);
void Puppet_setOptions(void *, s32, u32, u8);
extern f32 game_pictureTime;
extern M2C_UNK D_007351E0;

/* matching device: extract a vector low word. */
static inline s32 LaneX(s128 v)
{
    /* matching device: pass the rotated vector through t6. */
    register s128 input asm("t6") = v;
    /* matching device: keep the extracted scalar in t5. */
    register s32 w asm("t5");
    /* matching device: read the low lane without conversion. */
    __asm__("sll %0,%1,0" : "=r"(w) : "r"(input));
    return w;
}

static inline f32 AsFloat(u32 w) { union { u32 w; f32 f; } v; v.w = w; return v.f; }

/* Lets the enemy sink into the water in every frame; it blinks shortly before it is down. */
s32 enemy_Leave_updateBusy(void *arg0, s32 arg1) {
    /* matching device: align the outgoing vector. */
    u8 sp[0x10] __attribute__((aligned(16)));
    f32 temp_f0;
    s128 temp_t7;
    s32 temp_t7_2;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0xC) - (M2C_FIELD(arg0, f32 *, 8) * game_pictureTime);
    M2C_FIELD(arg0, f32 *, 0xC) = temp_f0;
    if (temp_f0 < 0.0f) {
        M2C_FIELD(arg0, f32 *, 0xC) = 0.0f;
    }
    temp_t7 = M2C_FIELD(arg0, s128 *, 0x20);
    s128 rot = EE_prot3w(temp_t7);

    f32 diff;
    {
        /* matching device: stage the value in $f1 before assignment. */
        register f32 stage asm("$f1") = AsFloat(LaneX(rot)) + M2C_FIELD(arg0, f32 *, 0xC);
        /* matching device: make the register binding visible to the compiler. */
        __asm__("" : "+f"(stage));
        diff = stage;
    }
    f32 bits = diff;
    M2C_FIELD(sp, s128 *, 0) = EE_pcpyld(EE_pcpyud(temp_t7, temp_t7), EE_pextlw(bits, temp_t7));
    Puppet_setPosition(M2C_FIELD(arg0, void **, 4), (s128 *)sp);
    if (M2C_FIELD(arg0, f32 *, 0xC) < 5.0f) {
        temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x10) + 1;
        M2C_FIELD(arg0, s32 *, 0x10) = temp_t7_2;
        Puppet_show(M2C_FIELD(arg0, void **, 4), (u8)((temp_t7_2 >> 1) & 1));
    }
    if (M2C_FIELD(arg0, f32 *, 0xC) == 0.0f) {
        Puppet_setOptions(M2C_FIELD(arg0, void **, 4), (s32)&D_007351E0, 0, 0);
        enemy_ActionMachine_dispatch(arg1, 2);
    }
    return 0;
}
