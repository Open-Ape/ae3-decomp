#include "common.h"

/* A 32-byte name, copied as two quadwords. Reading it as text as well is what orders the member stores. */
struct LightName {
    union {
        struct {
            s128 lo, hi;
        };
        char text[32];
    };
};

#ifdef VERSION_SCPS_15096
struct Light {
    u64 color, colorCopy;
    s32 f10;
    f32 f14, f18, f1C, f20, f24, f28, f2C, f30;
    f32 f34;
    s32 f38;
    u64 colorDefault;
    bool f48;
    s16 f4A;
    f32 f4C, f50, f54, f58, f5C, f60;
    s32 f64, f68;
    LightName name;
    s32 f90;
    bool f94;
    f32 f98;
    s128 fA0, fB0;
    f32 fC0, fC4, fC8;
    s32 fCC, fD0;
    f32 fD4;
};
#else
struct Light {
    s32 color, colorCopy, f08;
    f32 f0C, f10, f14, f18, f1C, f20, f24, f28;
    s32 f2C, f30, colorDefault;
    bool f38;
    s16 f3A;
    f32 f3C, f40, f44, f48, f4C, f50;
    s32 f54, f58;
    LightName name;
    s32 f80;
    bool f84;
    f32 f88;
    s128 f90, fA0;
    f32 fB0, fB4, fB8;
    s32 fBC, fC0;
    f32 fC4, fC8;
};
#endif

static inline LightName emptyName()
{
    LightName n;
    n.lo = 0;
    n.hi = 0;
    return n;
}

extern "C" {
void func_001E3F04(Light *);
void func_001E3CE4(Light *, LightName);
}

/* matching device: the shared constructor body has to be expanded in both copies. */
#ifdef VERSION_SCPS_15096
static inline __attribute__((always_inline)) void initLight(Light *p)
{
    p->f34 = 0.0f;
    p->f20 = p->f1C = 32.0f;
    p->f30 = p->f2C = 0.7f;
    p->f50 = p->f4C = 1.0f;
    p->fC8 = 1.0f;
    p->fC0 = p->fC4 = 0.9f;
    p->fA0 = 0;
    p->fB0 = 0;
    p->f14 = 10.0f;
    p->f18 = 50.0f;
    p->f24 = 2.0f;
    p->f28 = 8.0f;
    p->f4A = 3;
    p->f64 = 1;
    p->f98 = 5.0f;
    p->fCC = 255;
    p->f38 = 0;
    p->f48 = false;
    p->f68 = 0;
    p->f94 = false;
    p->fD4 = 0.0f;
    p->fD0 = 0;
    p->f10 = 0;
    p->f54 = 0.0f;
    p->f58 = 1.0f;
    p->f5C = p->f60 = p->f34;
    p->name = emptyName();
    func_001E3F04(p);
}
#else
static inline __attribute__((always_inline)) void initLight(Light *p)
{
    p->f1C = 0.0f;
    p->f40 = p->f3C = 1.0f;
    p->f18 = p->f14 = 32.0f;
    p->fB8 = 1.0f;
    p->f28 = p->f24 = 0.7f;
    p->fB0 = p->fB4 = 0.9f;
    p->f90 = 0;
    p->fA0 = 0;
    p->f0C = 10.0f;
    p->f10 = 50.0f;
    p->f20 = 8.0f;
    p->f3A = 3;
    p->f88 = 5.0f;
    p->f54 = 1;
    p->fBC = 255;
    p->f2C = 0;
    p->f30 = 0;
    p->f38 = false;
    p->f58 = 0;
    p->f84 = false;
    p->fC8 = 0.0f;
    p->fC4 = 0.0f;
    p->fC0 = 0;
    p->f08 = 0;
    p->f44 = 0.0f;
    p->f48 = 1.0f;
    p->f4C = p->f50 = p->f1C;
    p->name = emptyName();
    func_001E3F04(p);
}
#endif

/* The two functions are one constructor, emitted once for the base object and once for the complete object. */
extern "C" void func_001E3A54(Light *self, LightName name)
{
    initLight(self);
    func_001E3CE4(self, name);
}

extern "C" void func_001E3B9C(Light *self, LightName name)
{
    initLight(self);
    func_001E3CE4(self, name);
}
