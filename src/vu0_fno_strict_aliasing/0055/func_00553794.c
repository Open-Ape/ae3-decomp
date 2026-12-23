/* matching device: -fno-strict-aliasing keeps the object load after the name stores. */
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the masked VU0 operations and constant. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: bind the architectural VU constant. */
register Vec zeroOne asm("vf0");

static inline Words pair(f32 lo, f32 hi)
{
    Words result;
    /* matching device: pack two scalar low words before combining the two halves. */
    asm("ppacw %0,%2,%1" : "=r"(result) : "r"(lo), "r"(hi));
    return result;
}

static inline Vec unitY(void)
{
    Vec axis;
    /* matching device: write XZW and Y separately before reading the completed axis. */
    asm("" : "=j"(axis));
    axis = __builtin_mips5900_vsub(13, zeroOne, zeroOne, axis);
    return __builtin_mips5900_vaddbc(2, zeroOne, zeroOne, 8, axis);
}

struct Name { u128 a, b; };
struct Scene {
    u8 pad[12];
    void *object;
    s32 id;
    u8 *field14;
    s32 field18;
    u8 *field1C;
};

typedef struct Name Name;
typedef struct Scene Scene;
void *_Znwj(u32);
void func_001EA018(Name, void *, void *);
void func_00254094(void *, f32);
void func_002540E4(void *, u128, u128, u128, f32);
void func_00255284(s32, Name *, s32);
void func_00255718(const char *);
void func_0026CCF0(f32);
void func_0026F0A0(void);
void func_0027187C(void *);
void func_0027CE10(void *);
void *func_00281870(void);
void *func_002818B8(void *, void *);
void *func_00281994(void *);
_Bool func_00288498(s32, s32, s32);
u8 *func_002C204C(s32, s32, s32);
void *func_002C5D4C(void);
s32 func_002CF078(void *, Name *, s32);
u8 *func_002D2B88(s32, s32);
s32 func_002D3CCC(void *, s32);
u8 *func_002D6D38(s32);
Name Octaword_fromText(const char *);
#ifdef VERSION_SCPS_15096
void func_003658A4(void);
#else
void func_00363504(void);
#endif
void func_003648AC(Name *);
void func_0036EDFC(const char *);
extern void *D_0064943C;
extern s32 D_00649670;
extern const char D_00701270[], D_007012E0[], D_007012E8[], D_007012F8[];
extern const Name D_00701280, D_007012A0, D_007012C0;
extern void *D_0072D4D0;
extern s8 D_0072D4D8;

void func_00553794(Scene *self)
{
    Name name;
#ifdef VERSION_SCPS_15096
    func_003658A4();
#else
    func_00363504();
#endif
    name = Octaword_fromText(D_007012E0);
    func_003648AC(&name);
    func_0036EDFC(D_007012E8);
    if (!D_0072D4D8) {
        D_0072D4D8 = 1;
        D_0072D4D0 = 0;
    }
    if (!D_0072D4D0) {
        void *p = _Znwj(8);
        func_0027187C(p);
        D_0072D4D0 = p;
    }

    func_00255718(D_007012F8);
    /* matching device: read the handle before copying the name to the stack. */
    s32 handle = *(volatile s32 *)&D_00649670;
    name = D_00701280;
    func_00255284(handle, &name, 0);
    name = Octaword_fromText(D_00701270);
    func_001EA018(name, 0, 0);
    name = D_007012A0;
    /* matching device: keep the returned group in v0 until a1 holds the name address. */
    register void *g asm("v0") = func_00281870();
    /* matching device: pass the same name address in a1. */
    register Name *n asm("a1") = &name;
    /* matching device: keep the group and name live together before the call. */
    asm("" : "+r"(g) : "r"(n));
    func_002818B8(g, n);
    func_0026CCF0(0.0f);
    func_00288498(27, 32, 64);
    func_00288498(23, 8, 8);
    func_00288498(33, 8, 64);
    func_0026F0A0();
    self->object = func_002C5D4C();
    func_002D6D38((s32)self->object);
    self->field14 = func_002C204C((s32)self->object, 0, 7);
    name = D_007012C0;
    self->id = func_002CF078(self->object, &name, 0);
    self->field18 = func_002D3CCC(self->object, 0);
    self->field1C = func_002D2B88((s32)self->object, 0);
    func_0027CE10(func_00281994(func_00281870()));

    Vec y = unitY();
    Vec zero = __builtin_mips5900_vsub(15, zeroOne, zeroOne, zeroOne);
    Vec up = __builtin_mips5900_vsub(15, zero, y, zero);
    Words xy = pair(0.0f, 6.0f);
    Words eye = __builtin_mips5900_ppacw(pair(23.0f, 1.0f), xy);
    Words target = __builtin_mips5900_ppacw(pair(0.0f, 0.0f), xy);
    func_002540E4(D_0064943C, (u128)eye, (u128)target, (u128)up, 0.0f);
    func_00254094(D_0064943C, 60.0f);
}
