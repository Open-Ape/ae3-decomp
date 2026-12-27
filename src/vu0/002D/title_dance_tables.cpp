#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Name {
    s128 q[2];
    Name(const char *text);
};

/* matching device: the scalar lanes are packed without a memory round trip. */
struct Vec4 { s128 q; Vec4() {} explicit Vec4(s128 v) { q = v; } Vec4(f32 x, f32 y, f32 z, f32 w) { s128 xy; s128 zw; __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x)); __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));  q = (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy); }  };
static inline Vec4 operator*(const Vec4 &v, f32 k) { v4sf t = __builtin_mips5900_vmulf(15, (v4sf)v.q, k, t); return Vec4((s128)t); }

/* matching device: the two brown entries use separate forms so the shared product is copied once. */
static inline Vec4 MulB(Vec4 v, f32 k) { v4sf t = (v4sf)v.q; t = __builtin_mips5900_vmulf(15, t, k, t); v.q = (s128)t; return v; }
static inline Vec4 MulA(const Vec4 &v, f32 k) { v4sf t = __builtin_mips5900_vmulf(15, (v4sf)v.q, k, t); return Vec4((s128)t); }

/* One dance of the title screen: two motion names, the placement of the models and the two handlers. */
struct Dance {
    Name motion, partner;
    Vec4 center, facing, left, right, leftFacing, rightFacing;
    void (*start)(void *, const void *);
    void (*update)(void *);
};

extern "C" {
void Octaword_fromText(Name *, const char *) throw();
void mgsTitleScreen_startPairDance(void *, const void *);
void mgsTitleScreen_startGroupDance(void *, const void *);
void mgsTitleScreen_turnPair(void *);
void mgsTitleScreen_circlePair(void *);
void mgsTitleScreen_circleGroup(void *);
extern Vec4 D_00740E30[16];
extern Dance D_00740F30[11];
extern const char D_006FD398[], D_006FD440[], D_006FD450[], D_006FD468[], D_006FD480[], D_006FD490[], D_006FD4A8[], D_006FD4C0[], D_006FD4D0[], D_006FD4E0[], D_006FD4F8[], D_006FD508[], D_006FD520[], D_006FD538[], D_006FD548[], D_006FD558[], D_006FD570[], D_006FD588[], D_006FD5A0[], D_006FD5B8[];
}

inline Name::Name(const char *text) { Octaword_fromText(this, text); }

/* Constructs a table entry in place, as the initializer of a global array does. */
inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

/* Static initializer of the title screen tables: 16 model colours and 11 dances. */
extern "C" void mgsTitleScreen_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Vec4 *colors = D_00740E30;
        colors[0] = Vec4(159 / 255.0f, 63 / 255.0f, 10 / 255.0f, 1.0f);
        colors[1] = Vec4(226 / 255.0f, 165 / 255.0f, 98 / 255.0f, 1.0f) * .93f;
        colors[2] = Vec4(115 / 255.0f, 33 / 255.0f, 0, 1.0f) * .93f;
        colors[3] = Vec4(231 / 255.0f, 125 / 255.0f, 0, 1.0f) * .93f;
        colors[4] = Vec4(77 / 255.0f, 69 / 255.0f, 66 / 255.0f, 1.0f) * .9f;
        colors[5] = Vec4(57 / 255.0f, 181 / 255.0f, 74 / 255.0f, 1.0f) * .9f;
        colors[6] = Vec4(5 / 255.0f, 0, 0, 1.0f) * .9f;
        colors[7] = Vec4(32 / 255.0f, 112 / 255.0f, 27 / 255.0f, 1.0f) * .9f;
        colors[8] = Vec4(206 / 255.0f, 197 / 255.0f, 146 / 255.0f, 1.0f) * .9f;
        colors[9] = MulA(MulB(Vec4(141 / 255.0f, 80 / 255.0f, 34 / 255.0f, 1.0f), .9f), .5f);
        colors[10] = MulA(Vec4(141 / 255.0f, 80 / 255.0f, 34 / 255.0f, 1.0f), .9f);
        colors[11] = Vec4(182 / 255.0f, 174 / 255.0f, 123 / 255.0f, 1.0f) * .9f;
        colors[12] = Vec4(145 / 255.0f, 151 / 255.0f, 177 / 255.0f, 1.0f) * .9f;
        colors[13] = Vec4(98 / 255.0f, 105 / 255.0f, 134 / 255.0f, 1.0f) * .9f;
        colors[14] = Vec4(87 / 255.0f, 72 / 255.0f, 93 / 255.0f, 1.0f) * .9f;
        colors[15] = Vec4(48 / 255.0f, 34 / 255.0f, 34 / 255.0f, 1.0f) * .9f;
        Dance *dances = D_00740F30;
        /* matching device: an empty use of vf0 after the colour table. It keeps vf0 live past the last
         * multiply, which sets the order of the multiplies, and names the partner of the first dance. */
        register v4sf zero asm("vf0");
        const char *partner;
        asm("" : "=r"(partner) : "0"(D_006FD398), "r"(D_00740F30), "j"(zero));
        new (dances) Dance((Dance){ Name(D_006FD398), Name(partner), Vec4(0, 0, 0, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(5.0f, 0, 2.0f, 1.0f), Vec4(-5.0f, 0, -2.0f, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(0, 0, 1.0f, 0), mgsTitleScreen_startPairDance, mgsTitleScreen_turnPair }), ++dances,
        new (dances) Dance((Dance){ Name(D_006FD440), Name(D_006FD450), Vec4(0, 0, 0, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(5.0f, 0, 2.0f, 1.0f), Vec4(-5.0f, 0, -2.0f, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(0, 0, 1.0f, 0), mgsTitleScreen_startPairDance, mgsTitleScreen_turnPair }), ++dances,
        new (dances) Dance((Dance){ Name(D_006FD468), Name(D_006FD480), Vec4(0, 0, 0, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(3.0f, 0, 0, 1.0f), Vec4(-3.0f, 0, 0, 1.0f), Vec4(-1.0f, 0, 0, 0), Vec4(1.0f, 0, 0, 0), mgsTitleScreen_startPairDance, mgsTitleScreen_circlePair }), ++dances,
        new (dances) Dance((Dance){ Name(D_006FD490), Name(D_006FD4A8), Vec4(0, 0, 0, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(5.0f, 0, 0, 1.0f), Vec4(-5.0f, 0, 0, 1.0f), Vec4(-1.0f, 0, 0, 0), Vec4(1.0f, 0, 0, 0), mgsTitleScreen_startPairDance, mgsTitleScreen_circlePair }), ++dances,
        new (dances) Dance((Dance){ Name(D_006FD4C0), Name(D_006FD4D0), Vec4(0, 0, 0, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(5.0f, 0, 0, 1.0f), Vec4(-5.0f, 0, 0, 1.0f), Vec4(-1.0f, 0, 0, 0), Vec4(1.0f, 0, 0, 0), mgsTitleScreen_startPairDance, mgsTitleScreen_circlePair }), ++dances,
        new (dances) Dance((Dance){ Name(D_006FD4E0), Name(D_006FD4F8), Vec4(0, 0, 0, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(5.0f, 0, 0, 1.0f), Vec4(-5.0f, 0, 0, 1.0f), Vec4(-1.0f, 0, 0, 0), Vec4(1.0f, 0, 0, 0), mgsTitleScreen_startPairDance, mgsTitleScreen_circlePair }), ++dances,
        new (dances) Dance((Dance){ Name(D_006FD508), Name(D_006FD520), Vec4(0, 0, 0, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(5.0f, 0, 0, 1.0f), Vec4(-5.0f, 0, 0, 1.0f), Vec4(-1.0f, 0, 0, 0), Vec4(1.0f, 0, 0, 0), mgsTitleScreen_startPairDance, mgsTitleScreen_circlePair }), ++dances,
        new (dances) Dance((Dance){ Name(D_006FD538), Name(D_006FD548), Vec4(0, 0, 0, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(5.0f, 0, 0, 1.0f), Vec4(-5.0f, 0, 0, 1.0f), Vec4(-1.0f, 0, 0, 0), Vec4(1.0f, 0, 0, 0), mgsTitleScreen_startPairDance, mgsTitleScreen_circlePair }), ++dances,
        new (dances) Dance((Dance){ Name(D_006FD558), Name(D_006FD570), Vec4(0, 0, 0, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(3.0f, 0, 0, 1.0f), Vec4(-3.0f, 0, -3.0f, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(0, 0, 1.0f, 0), mgsTitleScreen_startPairDance, mgsTitleScreen_circlePair }), ++dances,
        new (dances) Dance((Dance){ Name(D_006FD588), Name(D_006FD588), Vec4(0, 0, 0, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(4.0f, 0, -1.0f, 1.0f), Vec4(-4.0f, 0, -1.0f, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(0, 0, -1.0f, 0), mgsTitleScreen_startPairDance, mgsTitleScreen_turnPair }), ++dances,
        new (dances) Dance((Dance){ Name(D_006FD5A0), Name(D_006FD5B8), Vec4(0, 0, -30.0f, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(0, 0, 0, 1.0f), Vec4(0, 0, 20.0f, 1.0f), Vec4(0, 0, 1.0f, 0), Vec4(0, 0, -1.0f, 0), mgsTitleScreen_startGroupDance, mgsTitleScreen_circleGroup }), ++dances;
    }
}
