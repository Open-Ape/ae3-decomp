#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline s128 SetY(s128 p, f32 y)
{
    s128 lo;
    /* matching device: replace Y and retain the X lane of p. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    Pair hi = __builtin_mips5900_pcpyud((Pair)p, (Pair)p);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline s128 SetW(s128 p)
{
    Words hi;
    /* matching device: combine Z with the homogeneous coordinate. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(1.0f), "r"(p));
    hi = __builtin_mips5900_prot3w(hi);
    return (s128)__builtin_mips5900_pcpyld((Pair)hi, (Pair)p);
}

/* Name and handle sizes follow the two stack slots passed to the lookup. */
typedef struct { s128 a, b; } Name;
typedef struct { u16 x, y; } Handle;
extern u8 D_0070D080[];
extern const char D_0070D070[], D_0070D0A8[];
void func_0033C35C(void *, s32);
void func_0033C2B4(void *);
void func_00344760(void *);
void *func_00354868(void *);
void Octaword_fromText(Name *, u8 *);
Handle *func_00165578(Handle *, Name *, Words);
void func_0020C0F8(f32, f32, f32, f32);
void func_00349B2C(void *, const char *);
void func_0033C314(void *);
void func_00344728(void *);

void func_0032F744(u8 *self)
{
    u8 *owner = M2C_FIELD(self, u8 **, 4);
    if (M2C_FIELD(owner, s32 *, 0x840) == 1 && !owner[0x47D]) {
        if (!self[0x44]) {
            Handle result;
            Name name;

            func_0033C35C(M2C_FIELD(owner, void **, 0x2E4), 0);
            void *obj = M2C_FIELD(self, void **, 0x34);
            func_0033C35C(obj, 1);
            func_0033C2B4(obj);
#ifdef VERSION_SCPS_15096
            func_00323938(M2C_FIELD(owner, void **, 4), 0);
#else
            func_00344760(owner);
#endif

            void *p = func_00354868(M2C_FIELD(obj, void **, 8));
            s128 pos = SetY(M2C_FIELD(p, s128 *, 0x10), M2C_FIELD(p, f32 *, 0x4C));
            Octaword_fromText(&name, D_0070D080);
            func_00165578(&result, &name, (Words)SetW(pos));
            func_0020C0F8(0.25f, 2.0f, 0.65f, 0.0f);
            func_00349B2C(owner + 0x3D0, D_0070D070);
            self[0x44] = 1;
        }
    } else if (self[0x44]) {
        void *obj = M2C_FIELD(self, void **, 0x34);
        func_0033C314(obj);
        func_0033C35C(obj, 0);
        func_0033C35C(M2C_FIELD(self, void **, 0x30), 1);
#ifdef VERSION_SCPS_15096
        func_00323938(M2C_FIELD(owner, void **, 4), 1);
#else
        func_00344728(owner);
#endif
        func_00349B2C(owner + 0x3D0, D_0070D0A8);
        self[0x44] = 0;
    }
}
