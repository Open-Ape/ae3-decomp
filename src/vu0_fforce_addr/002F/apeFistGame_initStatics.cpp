/* matching device: -fforce-addr keeps each table's address in one register, as elsewhere in this source area. */
/* Static construction of the three tables of the "apefist" minigame. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy;
    u128 zw;
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(f32 x, f32 y, f32 z) { q = MakeVec4(x, y, z, 0.0f); }
};

/* A playing field: its model and where it stands. */
struct Field {
    char name[0x40];
    s32 id;
    Vec4 position;
    Vec4 rotation;
    f32 size;
};

/* A camera move between two points and the demo scenes that use it. */
struct Shot {
    s32 field, unk4, unk8;
    f32 speed;
    Vec4 from, to;
    const char *scenes[4];
};

extern "C" {
extern Field D_00695470[5];
extern Shot D_00695720[3];
extern Vec4 D_00695E40[6][2];
}

/* Constructs a table entry in place, as the initializer of a global array does. */
inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

static inline s32 Id(s32 id)
{
    /* matching device: an extra step on the id gives the third field's copy its registers. */
    __asm__("" : "+r"(id));
    return id;
}

extern "C" void apeFistGame_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        /* One expression per table, so that every entry keeps its own temporary. */
        Field *fields = D_00695470;
        new (&fields[0]) Field((Field){ "/minigame/apefist/field_a", 0, Vec4(0.0f, 0.25f, -19.0f),
                                        Vec4(0.0f, -1.5707964f, 0.0f), 44.0f }),
        new (&fields[1]) Field((Field){ "/minigame/apefist/field_b", 1, Vec4(-494.0f, -64.75f, 1450.0f),
                                        Vec4(0.0f, 3.1415927f, 0.0f), 59.0f }),
        new (&fields[2]) Field((Field){ "/minigame/apefist/field_c", Id(2), Vec4(0.0f, 44.25f, 0.0f),
                                        Vec4(0.0f, 0.0f, 0.0f), 44.0f }),
        new (&fields[3]) Field((Field){ "/minigame/apefist/field_d", 3, Vec4(0.0f, 0.25f, 0.0f),
                                        Vec4(0.0f, 0.0f, 0.0f), 60.0f }),
        new (&fields[4]) Field((Field){ "/minigame/apefist/field_e", 4, Vec4(0.0f, 0.25f, 16.0f),
                                        Vec4(0.0f, 0.0f, 0.0f), 52.0f });

        Shot *shots = D_00695720;
        new (&shots[0]) Shot((Shot){ 0, 0, 0, 0.25f, Vec4(-123.0f, 18.0f, -3.0f), Vec4(-93.0f, 20.0f, -3.7f),
                                     { "apefist_opening" } }),
        new (&shots[1]) Shot((Shot){ 4, 0, 1, -1.0f, Vec4(-1.3f, 17.0f, -194.0f), Vec4(-1.6f, 15.0f, -166.0f),
                                     { "apefist_last" } }),
        new (&shots[2]) Shot((Shot){ 0, 0, 0, 0.25f, Vec4(-123.0f, 18.0f, -3.0f), Vec4(-93.0f, 20.0f, -3.7f),
                                     { "apefist_ending", "apefist_ending2" } });

        /* Pairs of points: probably a camera position and what it looks at. */
        Vec4 (*views)[2] = D_00695E40;
        views[0][0] = Vec4(-2.0f, 3.0f, 18.0f);
        views[0][1] = Vec4(0.0f, 5.0f, 0.0f);
        views[1][0] = Vec4(-16.0f, 5.0f, 10.0f);
        views[1][1] = Vec4(0.0f, 5.0f, 0.0f);
        views[2][0] = Vec4(-16.0f, 5.0f, -10.0f);
        views[2][1] = Vec4(0.0f, 5.0f, 0.0f);
        views[3][0] = Vec4(0.0f, 1.0f, 0.1f);
        views[3][1] = Vec4(0.0f, 7.0f, 0.0f);
        views[4][0] = Vec4(-16.0f, 20.0f, 10.0f);
        views[4][1] = Vec4(0.0f, 5.0f, 0.0f);
        views[5][0] = Vec4(-16.0f, 20.0f, -10.0f);
        views[5][1] = Vec4(0.0f, 5.0f, 0.0f);
    }
}
