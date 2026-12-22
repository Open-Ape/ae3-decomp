#include "m2c_ee_packed.h"

namespace CinemaFocus {

typedef float VecF __attribute__((vector_size(16)));
struct CinemaState { int unknown; u8 pending; int phase; int tail[2]; };
struct MenuManager;
struct Input {
    int pad, buttons;
    f32 x, y, z, axis;
};
struct Vector;
typedef int Words __attribute__((vector_size(16)));
struct NameWords { Words lo, hi; };

/* 32-byte text key, copied as one block. */
struct CinemaName {
    s128 lo, hi;
    CinemaName() {}
    CinemaName(const CinemaName &o) {
        /* matching device: the halves are read as quadwords and stored as vectors. */
        ((NameWords *)this)->lo = (Words)o.lo;
        ((NameWords *)this)->hi = (Words)o.hi;
    }
};

extern "C" {
f32 func_0044BD5C(u128, s32);
u128 func_0044BD80(u128, s32, f32);
}

/* A reference to one lane of a vector. */
struct Lane {
    Vector *const vector;
    const s32 index;
    Lane(Vector *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
    void operator=(f32 value) const;
    void operator=(const Lane &from) const;
};

struct Vector {
    u128 q;
    Vector() {}
    Vector(u128 v) { q = v; }
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 t;
    f32 f;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}
inline void Lane::operator=(f32 value) const { vector->q = func_0044BD80(vector->q, index, value); }
/* The plain copy and the lane updates call the shared code. */
inline void Lane::operator=(const Lane &from) const
{
    f32 value = func_0044BD5C(from.vector->q, from.index);
    vector->q = func_0044BD80(vector->q, index, value);
}

extern "C" {
/* Weak linkage preserves the conditional loads in the branch delay slots. */
extern CinemaState *D_006A5A98 __attribute__((weak));
extern void *D_006A59F8, *D_006A5AA0, *D_006A5AA4;
extern Input D_006496F8;
extern MenuManager *D_006A5B08;
extern char D_00699D38[];
/* The empty string shared with the other scenes of this file. */
extern const char D_006C9D50[];
extern bool D_00632748;
extern Vector D_007307E0, D_00730840, D_00730850, D_00730860;
extern f32 D_00730870;
extern s32 D_007307C4, D_007308A0, D_007308AC;
extern bool D_00730948, D_00730949;
extern const CinemaName D_006CA290, D_006CA2B0, D_006CA2D0, D_006CA2F0;
void func_00132930(CinemaState *);
void func_0011587C(void *, int);
void func_00115884(void *, u128);
void func_001158B8(void *, u128);
void func_00117A28(void *, int, u128);
u128 func_00117A54(void *, int);
void func_00118104(void *);
/* matching device: arguments typed as passed by this caller; the definition uses other types. */
void func_00118114(void *, int, int, int);
int func_001256E0(void *);
void func_00125E90(void *, int);
void func_00125EC8(void *);
void func_00125F60(void *, int, const char *, int, f32);
void func_0013273C(void *, f32, f32, f32);
void func_0013296C(CinemaState *, void (*)());
void func_0013FFC8(int);
int func_0026CC60();
/* matching device: arguments typed as passed by this caller; the definition uses other types. */
void func_00362178(CinemaName);
int func_0038AA78(void *, int);
void func_0038ADB4(MenuManager *);
int func_0038AE10(MenuManager *, int, int);
void func_0038B048(MenuManager *, int);
void func_0038B5C0(MenuManager *, int, const char *, const char *, CinemaName);
void *func_00497C90(int);
void func_0013FEA0();
void func_00141CC8();
void func_00144DF0();
}

/* x, y, z, w from the low lane up. */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline MenuManager *manager()
{
    if (!D_006A5B08) {
        MenuManager *p = (MenuManager *)::operator new(0x1000);
        func_0038ADB4(p);
        D_006A5B08 = p;
    }
    return D_006A5B08;
}
static inline void *cast() { return D_006A5AA4; }
static inline CinemaState *cinema()
{
    if (!D_006A5A98) {
        CinemaState *p = (CinemaState *)::operator new(sizeof(CinemaState));
        func_00132930(p);
        D_006A5A98 = p;
    }
    return D_006A5A98;
}
static inline bool start(CinemaState *state)
{
    if (state->pending) {
        state->pending = 0;
        return true;
    }
    return false;
}
template <int Phase> static inline bool in_phase(CinemaState *state) { return state->phase == Phase; }

static inline u8 skipped()
{
    if (D_00632748)
        return func_0026CC60() ^ 1;
    return 0;
}

static inline u128 lerp(const Vector &a, const Vector &b, f32 t)
{
    VecF from = (VecF)a.q;
    VecF d = (VecF)b.q;
    d = __builtin_mips5900_vsub(15, d, from, d);
    d = __builtin_mips5900_vmulf(15, d, t, d);
    from = __builtin_mips5900_vadd(15, from, d, from);
    return (u128)from;
}

extern "C" void func_00144304()
{
    MenuManager *m = manager();
    if (start(cinema())) {
        D_00730949 = true;
        D_00730948 = false;
        D_007307E0.q = func_00117A54(cast(), D_007307C4);
        func_0011587C(D_006A5AA0, 0);
        D_00730840[0] = D_007307E0[0];
        D_00730840[1] = D_007307E0[1] + 8.0f;
        D_00730840[2] = D_007307E0[2];
        D_00730850.q = D_00730860.q = Vec4(0, 0, 0, 0);
        D_00730850[0] = D_007307E0[0];
        D_00730850[1] = D_007307E0[1] + 18.0f;
        D_00730850[2] = D_007307E0[2] + 30.0f;
        D_00730860[0] = D_007307E0[0];
        D_00730860[1] = D_007307E0[1] + 57.6f;
        D_00730860[2] = D_007307E0[2] + 120.0f;
        D_007308AC = func_0038AE10(m, 4, 16);
        func_0038B5C0(m, D_007308AC, "cinema_text", "cinema_saru_221", D_006CA290);
        func_00125F60(func_00497C90(0), 0, D_006C9D50, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
    }
    cinema();
    if (in_phase<1>(cinema())) {
        if (D_00632748)
            return;
        char *pad = D_00699D38;
        Input *input = &D_006496F8;
        if (!(input->buttons & 2)) {
            if (func_001256E0(func_00497C90(0)) & D_00730949) {
                func_00362178(D_006CA2B0);
                func_0038B048(m, D_007308AC);
                D_007308AC = -1;
                func_00125F60(func_00497C90(0), 1, "cinema_saru_232", 0, -1.0f);
                func_00125E90(func_00497C90(0), 4);
                D_00730949 = false;
            } else if (func_0038AA78(pad, 0) == 5) {
                func_00362178(D_006CA2D0);
                D_00730948 = true;
            } else if (func_0038AA78(pad, 0) == 6) {
                func_00362178(D_006CA2F0);
                func_0013296C(cinema(), func_00141CC8);
            } else if (func_0038AA78(pad, 0) == 10) {
                func_00125EC8(func_00497C90(0));
            }
        }
        if (!D_00730949) {
            func_00117A28(cast(), D_007307C4, D_007307E0.q);
            func_00118114(cast(), D_007307C4, 0, 0);
            D_007307E0.q = func_00117A54(cast(), D_007307C4);
            D_00730840.q = D_007307E0.q;
            D_00730840[1] = D_007307E0[1] + 8.0f;
            D_00730850[0] = D_007307E0[0];
            D_00730850[1] = D_007307E0[1] + 18.0f;
            D_00730850[2] = D_007307E0[2] + 30.0f;
            D_00730860[0] = D_007307E0[0];
            D_00730860[1] = D_007307E0[1] + 57.6f;
            D_00730860[2] = D_007307E0[2] + 120.0f;
            D_00730870 += input->axis * 0.02f;
            if (D_00730870 <= 0.0f)
                D_00730870 = 0.0f;
            if (D_00730870 >= 1.0f)
                D_00730870 = 1.0f;
            func_00115884(D_006A5AA0, lerp(D_00730850, D_00730860, D_00730870));
            func_001158B8(D_006A5AA0, D_00730840.q);
        } else {
            func_00118104(cast());
        }
    }
    if (in_phase<2>(cinema())) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
        func_0013FFC8(D_007308A0);
    }
    if (in_phase<3>(cinema())) {
        if (skipped())
            func_0013296C(cinema(), func_0013FEA0);
        else if (D_00730948)
            func_0013296C(cinema(), func_00144DF0);
    }
}

} // namespace CinemaFocus
