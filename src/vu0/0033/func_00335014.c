#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

s32 func_001651E4();
void func_00165220();
void func_0016525C();
void *func_0016533C();
void func_00165410(void *, f32);
void *func_00165518();
M2C_UNK func_00165578();
void func_0031C378();
void func_00334A34();
void func_00334A80();
void func_00334B20();
void func_0033543C(void *);
void *func_0033A430();
s32 func_0033C3B4();
s128 func_0034526C();
s32 func_00351630();
void Octaword_fromText(void *, const void *);
f32 fastSin(f32);
extern f32 D_00635484;
extern void *D_00697204;
extern void *D_00697CF4;
extern s32 D_00697CF8;
typedef struct { s128 lo, hi; } Name;
extern Name D_0070E7D0;
extern M2C_UNK D_0070E7F0;
extern M2C_UNK D_0070E800;
extern M2C_UNK D_0070E810;

typedef float Vec __attribute__((vector_size(16)));
typedef struct { s32 word; } __attribute__((packed)) Packed;

/* matching device: keep the truncated angle in the FPU. */
static inline f32 Trunc(f32 x)
{
    f32 r;
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

/* matching device: clamp the countdown in a word lane. */
static inline s32 Tick(s32 x)
{
    /* matching device: keep the packed clamp in t7 and its scalar result in t6. */
    register s32 v asm("t7");
    register s32 out asm("t6");
    __asm__("pmaxw %0,%1,%2" : "=r"(v) : "r"(x - 1), "0"(0));
    __asm__("sll %0,%1,0" : "=r"(out) : "r"(v));
    return out;
}

/* Ends the state: clears both countdowns, stops its effects and starts the pause before the next one. */
static inline void finishState(void)
{
    void *current = D_00697204;

    M2C_FIELD(current, s32 *, 0x84) = 0;
    M2C_FIELD(current, s32 *, 0x88) = 0;
    M2C_FIELD(current, s32 *, 0xC4) = 0;
    M2C_FIELD(M2C_FIELD(current, void **, 0xC0), void (**)(void *), 4)(current + 0xC0);
    func_00334A80();
    func_00334B20();
    func_0016525C(current + 0x104, 1);
    func_0031C378(D_00697CF8);
    M2C_FIELD(D_00697204, s32 *, 0x8C) = (s32) (M2C_FIELD(D_00697CF4, f32 *, 0xB4) * D_00635484);
}

/* A flag of the owner that keeps X and Z of the offset at zero. The Japanese version does not test it. */
#ifdef VERSION_SCPS_15096
#define FLAG_1000(owner) 0
#else
#define FLAG_1000(owner) (M2C_FIELD(owner, s32 *, 0x48C) & 0x1000)
#endif

void func_00335014(void *self)
{
    u8 scratch[0x40] __attribute__((aligned(16)));
    f32 angle;
    f32 wrapped;
    s128 *position;
    s32 active;
    s32 timer;
    s32 enabled;
    s32 remaining;
    f32 y;
    s128 v, lo, hi;
    void *first;
    void *second;
    void *owner;
    void *third;
    void *slot104;
    void *slot100;
    void *oldSlot;
    void *obj;
    void *record;
    void *record2;
    void *record3;

    owner = M2C_FIELD(self, void **, 0x6C);
    if (M2C_FIELD(owner, u8 *, 0x47D) != 0) {
        if (M2C_FIELD(self, s32 *, 0x84) > 0) {
            M2C_FIELD(self, s32 *, 0x88) = 0;
            M2C_FIELD(self, s32 *, 0x84) = 1;
        }
    }
    enabled = 0;
    if (M2C_FIELD(owner, u8 *, 0x47D) == 0) {
        enabled = M2C_FIELD(owner, u8 *, 0x850) == 0;
    }
    active = func_0033C3B4(self);
    func_0033543C(self);
    angle = M2C_FIELD(self, f32 *, 0x90) + 0.08726645f;
    wrapped = angle - (Trunc(angle / 6.2831855f) * 6.2831855f);
    M2C_FIELD(self, f32 *, 0x90) = wrapped;
    y = fastSin(wrapped) * 0.6f;
    v = 0;
    if (!FLAG_1000(owner)) {
        Vec pos = (Vec)func_0034526C(owner);
        v = (s128)__builtin_mips5900_vmulf(15, pos, 3.0f, pos);
    }
    /* matching device: replace the Y channel. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    hi = m2c_ee_pcpyud(v, v);
    M2C_FIELD(self, s128 *, 0xA0) = m2c_ee_pcpyld(hi, lo);
    timer = M2C_FIELD(self, s32 *, 0x84);
    if (timer == 0) {
        if (enabled != 0) {
            if (M2C_FIELD(self, s32 *, 0x8C) == 0) {
                if (func_00351630(self + 0xC0) >= 0) {
                    slot104 = self + 0x104;
                    void *state = D_00697204;
                    s32 frames = M2C_FIELD(state, s32 *, 0x80);
                    s32 period = (s32)(M2C_FIELD(D_00697CF4, f32 *, 0xB0) * D_00635484);
                    M2C_FIELD(state, s32 *, 0x84) = frames;
                    M2C_FIELD(state, s32 *, 0x88) = period;
                    void *target = M2C_FIELD(self, void **, 4);
                    obj = func_0033A430(target);
                    first = obj;
                    position = obj + 0x30;
                    Octaword_fromText(scratch + 0x10, &D_0070E7F0);
                    func_00165518(scratch, scratch + 0x10, M2C_FIELD(first, s128 *, 0x30), m2c_ee_vec4_bits(1.5f, 1.5f, 1.5f, 0.0f));
                    record = func_0016533C(scratch);
                    M2C_FIELD(record, s32 *, 0) = -1;
                    M2C_FIELD(record, s32 *, 4) = 0;
                    M2C_FIELD(func_0016533C(scratch), s128 **, 8) = position;
                    second = func_0033A430(M2C_FIELD(self, void **, 4));
                    func_00165220(slot104);
                    Octaword_fromText(scratch + 0x10, &D_0070E800);
                    func_00165578(scratch + 0x30, scratch + 0x10, M2C_FIELD(second, s128 *, 0x30));
                    M2C_FIELD(self, Packed *, 0x104) = M2C_FIELD(scratch, Packed *, 0x30);
                    record2 = func_0016533C(slot104);
                    M2C_FIELD(record2, s32 *, 0) = -1;
                    M2C_FIELD(record2, s32 *, 4) = 0;
                    M2C_FIELD(func_0016533C(slot104), void **, 0x14) = second;
                    func_00165410(slot104, 0.5f);
                    func_00334B20();
                    M2C_FIELD(scratch, Name *, 0x10) = D_0070E7D0;
                    func_00334A34(scratch + 0x10);
                }
            }
        }
    } else {
#ifdef VERSION_SCPS_15096
        if (M2C_FIELD(self, s32 *, 0x88) > 0 && M2C_FIELD(self, s32 *, 0xD4) > 0) {
            M2C_FIELD(self, s32 *, 0x88) = Tick(M2C_FIELD(self, s32 *, 0x88));
        } else if (timer > 0 && (M2C_FIELD(self, s32 *, 0x84) = timer - 1) == 0) {
            finishState();
        }
#else
        if (M2C_FIELD(self, s32 *, 0x88) > 0) {
            if (M2C_FIELD(self, s32 *, 0xD4) > 0) {
                M2C_FIELD(self, s32 *, 0x88) = Tick(M2C_FIELD(self, s32 *, 0x88));
            } else {
                goto decrement;
            }
        } else {
decrement:
            remaining = timer - 1;
            M2C_FIELD(self, s32 *, 0x84) = remaining;
            if (remaining <= 0) {
                finishState();
            }
        }
#endif
        M2C_FIELD(self, f32 *, 0x90) = 0.0f;
        M2C_FIELD(self, f32 *, 0x124) = -0.5235987f;
    }
    M2C_FIELD(self, s32 *, 0x8C) = Tick(M2C_FIELD(self, s32 *, 0x8C));
    if (active != 0) {
        slot100 = self + 0x100;
        if (func_001651E4(slot100) == 0) {
            third = func_0033A430(M2C_FIELD(self, void **, 4));
            func_00165220(slot100);
            Octaword_fromText(scratch + 0x10, &D_0070E810);
            func_00165578(scratch + 0x30, scratch + 0x10, M2C_FIELD(third, s128 *, 0x30));
            M2C_FIELD(self, Packed *, 0x100) = M2C_FIELD(scratch, Packed *, 0x30);
            record3 = func_0016533C(slot100);
            M2C_FIELD(record3, s32 *, 4) = 0;
            M2C_FIELD(record3, s32 *, 0) = -1;
            M2C_FIELD(func_0016533C(slot100), void **, 0x14) = third;
            func_00165410(slot100, 0.5f);
        }
    } else {
        oldSlot = self + 0x100;
        if (func_001651E4(oldSlot) != 0) {
            func_00165220(oldSlot);
        }
    }
}
