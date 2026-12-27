/* Static construction of eight tables of ape attack motions. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    s128 q[2];
    Name(const char *text);
};

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy;
    u128 zw;
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(f32 x, f32 y, f32 z, f32 w) { q = MakeVec4(x, y, z, w); }
};

/* One motion: its name, two segments with their radii and the times that matter. Field names are inferred. */
struct Attack {
    Name motion;
    Vec4 center;
    f32 radius;
    Vec4 from, to, tip;
    f32 tipRadius;
    Vec4 back;
    f32 begin, end;
    f32 window[4];
    f32 extra[4];
};

extern "C" {
void Octaword_fromText(Name *, const char *) throw();
extern Attack D_00693F30[1];
extern Attack D_00693FF0[2];
extern Attack D_00694170[2];
extern Attack D_006942F0[1];
extern Attack D_006943B0[1];
extern Attack D_00694470[5];
extern Attack D_00694830[5];
extern Attack D_00694BF0[1];
}

inline Name::Name(const char *text) { Octaword_fromText(this, text); }

/* Constructs a table entry in place, as the initializer of a global array does. */
inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

extern "C" void apeFistCharacter_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Attack *a = D_00693F30;
        new (a) Attack((Attack){ "ape_mng_fightingpose_b", Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f,
            Vec4(0.0f, 0.0f, 0.0f, 0.0f), Vec4(0.0f, -0.025f, 0.0f, 0.0f),
            Vec4(0.0f, -0.5f, 0.0f, 0.0f), 0.0f,
            Vec4(0.0f, -0.5f, 0.0f, 0.0f), 0.0f, 0.0f, {}, {} });
    }
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Attack *a = D_00693FF0;
        new (a) Attack((Attack){ "ape_mng_fightingpose_b", Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f,
            Vec4(0.0f, 0.0f, 0.0f, 0.0f), Vec4(0.02f, -0.025f, 0.0f, 0.0f),
            Vec4(0.15f, -0.5f, 0.0f, 0.0f), 2.0f,
            Vec4(0.0f, -0.5f, 0.0f, 0.0f), 0.0f, 0.0f, {}, {} }),
        new (++a) Attack((Attack){ "ape_mng_fightingpose_b", Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f,
            Vec4(0.0f, 0.0f, 0.0f, 0.0f), Vec4(-0.02f, -0.025f, 0.0f, 0.0f),
            Vec4(-0.15f, -0.5f, 0.0f, 0.0f), 2.0f,
            Vec4(0.0f, -0.5f, 0.0f, 0.0f), 0.0f, 0.0f, {}, {} });
    }
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Attack *a = D_00694170;
        new (a) Attack((Attack){ "ape_mng_fightingmovf_b", Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.2f,
            Vec4(0.04f, 0.0f, 0.0f, 0.0f), Vec4(0.2f, -0.025f, 0.0f, 0.0f),
            Vec4(1.0f, -0.5f, 0.0f, 0.0f), 0.3f,
            Vec4(-0.025f, -0.5f, 0.0f, 0.0f), 0.0f, 0.8f, {}, {} }),
        new (++a) Attack((Attack){ "ape_mng_fightingmovb_b", Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.2f,
            Vec4(0.0f, 0.0f, 0.0f, 0.0f), Vec4(-0.2f, -0.025f, 0.0f, 0.0f),
            Vec4(-1.0f, -0.5f, 0.0f, 0.0f), 0.3f,
            Vec4(0.025f, -0.5f, 0.0f, 0.0f), 0.0f, 0.8f, {}, {} });
    }
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Attack *a = D_006942F0;
        new (a) Attack((Attack){ "ape_nrm_grd2_b", Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f,
            Vec4(0.0f, 0.0f, 0.0f, 0.0f), Vec4(0.0f, -0.025f, 0.0f, 0.0f),
            Vec4(0.0f, -0.5f, 0.0f, 0.0f), 0.0f,
            Vec4(0.0f, -0.5f, 0.0f, 0.0f), 0.0f, 0.0f, {}, {} });
    }
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Attack *a = D_006943B0;
        new (a) Attack((Attack){ "ape_cow_shot1_b", Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f,
            Vec4(-0.8f, 0.0f, 0.0f, 0.0f), Vec4(0.0f, -0.025f, 0.0f, 0.0f),
            Vec4(-0.8f, -0.5f, 0.0f, 0.0f), 0.0f,
            Vec4(0.05f, -0.5f, 0.0f, 0.0f), 0.0f, 1.0f, { 1.0f }, {} });
    }
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Attack *a = D_00694470;
        new (a) Attack((Attack){ "ape_nrm_atkwlk_b", Vec4(0.2f, 0.0f, 0.0f, 0.0f), 0.2f,
            Vec4(0.2f, 0.0f, 0.0f, 0.0f), Vec4(0.01f, 0.0f, 0.0f, 0.0f),
            Vec4(0.4f, 0.0f, 0.0f, 0.0f), 0.7f,
            Vec4(-0.05f, 0.0f, 0.0f, 0.0f), 0.3f, 0.8f, { 0.25f, 0.5f, 7.0f, 0.0f }, {} }),
        new (++a) Attack((Attack){ "ape_nrmr_atk2_b", Vec4(0.2f, 0.0f, 0.0f, 0.0f), 0.3f,
            Vec4(0.2f, 0.4f, 0.0f, 0.0f), Vec4(0.05f, -0.05f, 0.0f, 0.0f),
            Vec4(1.0f, 0.4f, 0.0f, 0.0f), 0.5f,
            Vec4(-0.05f, -0.05f, 0.0f, 0.0f), 0.3f, 0.8f, { 0.3f, 0.5f, 7.0f, 0.0f }, {} }),
        new (++a) Attack((Attack){ "ape_nrmr_atk1_b", Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.25f,
            Vec4(0.2f, 0.6f, 0.0f, 0.0f), Vec4(0.02f, -0.04f, 0.0f, 0.0f),
            Vec4(0.3f, 0.6f, 0.0f, 0.0f), 0.5f,
            Vec4(-0.01f, -0.04f, 0.0f, 0.0f), 0.3f, 0.8f, { 0.3f, 0.42f, 8.5f, 0.0f }, {} }),
        new (++a) Attack((Attack){ "ape_nrmr_atk3_b", Vec4(0.2f, 0.0f, 0.0f, 0.0f), 0.45f,
            Vec4(0.2f, 0.4f, 0.0f, 0.0f), Vec4(0.05f, -0.05f, 0.0f, 0.0f),
            Vec4(1.0f, 0.4f, 0.0f, 0.0f), 0.6f,
            Vec4(-0.05f, -0.05f, 0.0f, 0.0f), 0.3f, 0.8f, { 0.45f, 0.6f, 7.0f, 0.0f }, {} }),
        new (++a) Attack((Attack){ "ape_dar_dotsuki_b", Vec4(0.2f, 0.0f, 0.0f, 0.0f), 0.2f,
            Vec4(0.4f, 0.0f, 0.0f, 0.0f), Vec4(0.0f, 0.0f, 0.0f, 0.0f),
            Vec4(0.4f, 0.0f, 0.0f, 0.0f), 0.35f,
            Vec4(-0.4f, 0.0f, 0.0f, 0.0f), 0.3f, 0.8f, { 0.32f, 0.6f, 9.0f, 0.0f }, {} });
    }
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Attack *a = D_00694830;
        new (a) Attack((Attack){ "ape_kfu_dmg3_b", Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f,
            Vec4(-0.8f, 0.0f, 0.0f, 0.0f), Vec4(0.0f, -0.025f, 0.0f, 0.0f),
            Vec4(-0.8f, -0.5f, 0.0f, 0.0f), 0.0f,
            Vec4(0.05f, -0.5f, 0.0f, 0.0f), 0.0f, 0.8f, {}, {} }),
        new (++a) Attack((Attack){ "ape_kfu_dmg1_b", Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f,
            Vec4(-0.8f, 0.0f, 0.0f, 0.0f), Vec4(0.0f, -0.025f, 0.0f, 0.0f),
            Vec4(-0.8f, -0.5f, 0.0f, 0.0f), 0.0f,
            Vec4(0.05f, -0.5f, 0.0f, 0.0f), 0.0f, 0.8f, {}, {} }),
        new (++a) Attack((Attack){ "ape_nrm_dmgsb_b", Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f,
            Vec4(-0.8f, 0.0f, 0.0f, 0.0f), Vec4(0.0f, -0.025f, 0.0f, 0.0f),
            Vec4(-0.8f, -0.5f, 0.0f, 0.0f), 0.0f,
            Vec4(0.05f, -0.5f, 0.0f, 0.0f), 0.0f, 0.8f, {}, {} }),
        new (++a) Attack((Attack){ "ape_kfu_dmg1_b", Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f,
            Vec4(-0.8f, 0.0f, 0.0f, 0.0f), Vec4(0.0f, -0.025f, 0.0f, 0.0f),
            Vec4(-0.8f, -0.5f, 0.0f, 0.0f), 0.0f,
            Vec4(0.05f, -0.5f, 0.0f, 0.0f), 0.0f, 0.8f, {}, {} }),
        new (++a) Attack((Attack){ "ape_kfu_dmg3_b", Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f,
            Vec4(-0.8f, 0.0f, 0.0f, 0.0f), Vec4(0.0f, -0.025f, 0.0f, 0.0f),
            Vec4(-0.8f, -0.5f, 0.0f, 0.0f), 0.0f,
            Vec4(0.05f, -0.5f, 0.0f, 0.0f), 0.0f, 0.8f, {}, {} });
    }
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Attack *a = D_00694BF0;
        new (a) Attack((Attack){ "ape_kfu_dmg9_b", Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f,
            Vec4(-0.1f, 0.0f, 0.0f, 0.0f), Vec4(-0.02f, -0.01f, 0.0f, 0.0f),
            Vec4(-0.2f, -0.05f, 0.0f, 0.0f), 0.35f,
            Vec4(0.01f, -0.05f, 0.0f, 0.0f), 0.0f, 0.8f, {}, {} });
    }
}
