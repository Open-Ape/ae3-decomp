/* The two timers select the effect and its follow-up action. Field names are inferred. */
#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
typedef int v4si __attribute__((vector_size(16)));

void *_Znwj(u32);
void func_00165388(u16 *, s32, f32);
void *func_00165494(void *, s128 *, s128, s128, s128);
void func_00168AD8(f32, f32);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(void *, const Name *);
void func_003781D0(void *, void *);
void *func_00378974(void *, void **);
s32 func_0037A6A8(f32, f32, f32);
void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
void Timer_advance(f32 *, f32);
f32 func_0037B960(const char *, f32);
Name func_0037BDC8(const char *, const char *);
void func_0037C0D8(const char *);
void func_005E1B04(void *);
void func_005E1DE8(void *);
typedef struct Vec { u128 v; } Vec;
typedef struct Obj Obj;
Vec *func_005E25D0(Vec *, Obj *);
extern f32 D_00635488;
extern M2C_UNK IdleState_006B5308_vtable;
extern char D_00718B08[], D_00718B28[], D_00718BB0[], D_00718BC0[];
extern char D_00718CB8[], D_00718CC8[], D_00718CE0[], D_00718CF8[];
extern char D_00718D08[], D_00718D20[];

/* matching device: pack the low lanes without converting to 128-bit arithmetic. */
#define PackPair(a, b) ({ s128 xy; __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(a), "r"(b)); xy; })
/* matching device: pack the four word comparisons into the name equality flag. */
static inline s32 SameHalf(s128 a, s128 b)
{
    v4si eq = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 flag;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(flag) : "r"(eq));
    return flag;
}

void LaserState_onUpdate(void *self)
{
    u8 scratch[0xC0] __attribute__((aligned(16)));
    M2C_UNK **effect;
    f32 angle;
    f32 step;
    f32 value;
    f32 elapsed;
    f32 secondValue;
    f32 secondElapsed;
    s128 scale;
    s32 mode;
    s32 equal;
    void *actor;
    void *target;
    f32 *timer;
    void *updated;

    func_0037C0D8(D_00718B08);
    actor = M2C_FIELD(self, void **, 0x14);
    M2C_FIELD(self, s32 *, 0x44) = (s32) (M2C_FIELD(self, s32 *, 0x44) + 1);
    M2C_FIELD(actor, f32 *, 0x1F0) = (f32) (M2C_FIELD(actor, f32 *, 0x1F0) + (func_0037B960(D_00718CB8, 0) * D_00635488));
    updated = M2C_FIELD(self, void **, 0x14);
    angle = M2C_FIELD(updated, f32 *, 0x1F0);
    if (angle > 6.2831855f) {
        M2C_FIELD(updated, f32 *, 0x1F0) = (f32) (angle - 6.2831855f);
    }
    Timer_advance(self + 0x40, 1.0f);
    target = M2C_FIELD(self, void **, 0x14);
    M2C_FIELD(target, f32 *, 0x1A0) = func_0037B960(D_00718CC8, 0);
    if (M2C_FIELD(self, u8 *, 0x48) == 0) {
        timer = self + 0x4C;
        Timer_advance(timer, 1.0f);
        step = D_00635488;
        if (func_0037A6A8(Timer_get(timer), 0.2f, step) != 0) {
            value = func_0037B960(D_00718CE0, 0);
            func_00168AD8(value, func_0037B960(D_00718CF8, 0));
            *(Name *)(scratch + 0x30) = func_0037BDC8(D_00718D08, D_00718BC0);
            /* matching device: keep constructor arguments in call order. */
            register const char *str asm("a1") = (const char *)(scratch + 0x30);
            /* matching device: leave the source move in the delay slot. */
            __asm__("" : "+r"(str));
            Octaword_fromText((Name *)(scratch + 0x10), str);
            func_005E25D0((Vec *)(scratch + 0x50), M2C_FIELD(self, Obj **, 0x14));
            s128 xyPair = PackPair(1.0f, 1.0f);
            s128 zwPair = PackPair(0.0f, 1.0f);
            scale = (s128)__builtin_mips5900_ppacw((v4si)zwPair, (v4si)xyPair);
            func_00165494(scratch, &M2C_FIELD(scratch, s128 *, 0x10), (s128)M2C_FIELD(scratch, Vec *, 0x50).v, scale, scale);
            func_00165388((u16 *)scratch, 1, 0.0f);
        }
        elapsed = Timer_get(timer);
        if ((func_0037B960(D_00718CE0, 0) + 0.2f) < elapsed) {
            M2C_FIELD(self, _Bool *, 0x48) = 1U;
            M2C_FIELD(self, s32 *, 0x58) = 0;
            M2C_FIELD(self, s32 *, 0x5C) = 0;
            M2C_FIELD(self, f32 *, 0x4C) = 0.0f;
            M2C_FIELD(self, f32 *, 0x50) = 0.0f;
        }
    } else {
        Timer_advance(self + 0x50, 1.0f);
        M2C_FIELD(self, s32 *, 0x58) = (s32) (M2C_FIELD(self, s32 *, 0x58) + 1);
        func_0037C0D8(D_00718B08);
        secondValue = func_0037B960(D_00718D20, 0);
        func_00168AD8(secondValue, func_0037B960(D_00718CF8, 0));
        mode = M2C_FIELD(self, s32 *, 0x54);
        if (mode == 0) {
            func_005E1DE8(self);
        } else if (mode == 1) {
            func_005E1B04(self);
        }
        func_0037C0D8(D_00718B08);
        secondElapsed = M2C_FIELD(self, f32 *, 0x50);
        if (func_0037B960(D_00718D20, 0) < secondElapsed) {
            M2C_FIELD(self, f32 *, 0x4C) = 0.0f;
            M2C_FIELD(self, _Bool *, 0x48) = 0U;
        }
    }
    func_00378974(&M2C_FIELD(scratch, s128 *, 0x30), M2C_FIELD(M2C_FIELD(self, void **, 0x14), void ***, 0x190));
    Octaword_fromText((Name *)(scratch + 0x10), D_00718BB0);
    equal = 0;
    if (SameHalf(M2C_FIELD(scratch, s128 *, 0x30), M2C_FIELD(scratch, s128 *, 0x10)) != 0) {
        equal = SameHalf(M2C_FIELD(scratch, s128 *, 0x40), M2C_FIELD(scratch, s128 *, 0x20)) != 0;
    }
    if (equal == 0) {
        effect = _Znwj(0x50);
        Octaword_fromText((Name *)(scratch + 0x30), D_00718B28);
        EntityState_construct_base(effect, (Name *)(scratch + 0x30));
        *effect = &IdleState_006B5308_vtable;
        Timer_set((void *)effect + 0x40, 0);
        func_003781D0(self, effect);
    }
}
