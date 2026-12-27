#include "m2c_ee_packed.h"
#include "cinema_state.h"

namespace CinemaFocus {

typedef float VecF __attribute__((vector_size(16)));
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
f32 simd_Vector_get(u128, s32);
u128 simd_Vector_with(u128, s32, f32);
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
inline void Lane::operator=(f32 value) const { vector->q = simd_Vector_with(vector->q, index, value); }
/* The plain copy and the lane updates call the shared code. */
inline void Lane::operator=(const Lane &from) const
{
    f32 value = simd_Vector_get(from.vector->q, from.index);
    vector->q = simd_Vector_with(vector->q, index, value);
}

extern "C" {
extern void *D_006A5AA0, *D_006A5AA4;
extern Input pads_states;
extern MenuManager *windowManager;
extern char menuKeys[];
/* The empty string shared with the other scenes of this file. */
extern const char D_006C9D50[];
extern bool D_00632748;
extern Vector D_007307E0, D_00730840, D_00730850, D_00730860;
extern f32 D_00730870;
extern s32 D_007307C4, D_007308A0, D_007308AC;
extern bool D_00730948, D_00730949;
extern const CinemaName D_006CA290, D_006CA2B0, D_006CA2D0, D_006CA2F0;
void cameraKeeper_select(void *, int);
void cameraKeeper_setPosition(void *, u128);
void cameraKeeper_setTarget(void *, u128);
void castKeeper_setActorPosition(void *, int, u128);
u128 castKeeper_getActorPosition(void *, int);
void castKeeper_resetWalkPace(void *);
/* matching device: arguments typed as passed by this caller; the definition uses other types. */
void castKeeper_walkActor(void *, int, int, int);
int ButtonHelp_isActionOrShoulderPressed(void *);
void ButtonHelp_setKind(void *, int);
void ButtonHelp_toggleText(void *);
void ButtonHelp_setText(void *, int, const char *, int, f32);
void CinemaClock_draw(void *, f32, f32, f32);
void CinemaState_setNext(CinemaState *, void (*)());
void monkeyScreen_poseOthers(int);
int screenFade_isBusy();
/* matching device: arguments typed as passed by this caller; the definition uses other types. */
void sound_play(CinemaName);
int MenuKeys_get(void *, int);
void WindowManager_construct(MenuManager *);
int WindowManager_open(MenuManager *, int, int);
void WindowManager_close(MenuManager *, int);
void WindowManager_showMessage(MenuManager *, int, const char *, const char *, CinemaName);
void *buttonHelp_getInstance(int);
void monkeyScreen_abort();
void monkeyScreen_slideMenuIn();
void monkeyScreen_playAction();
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
    if (!windowManager) {
        MenuManager *p = (MenuManager *)::operator new(0x1000);
        WindowManager_construct(p);
        windowManager = p;
    }
    return windowManager;
}
static inline void *cast() { return D_006A5AA4; }
static inline u8 skipped()
{
    if (D_00632748)
        return screenFade_isBusy() ^ 1;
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

/* Lets the player turn the monkey with the stick to the direction in which it performs the chosen action. */
extern "C" void monkeyScreen_chooseActionDirection()
{
    MenuManager *m = manager();
    if (start(cinema())) {
        D_00730949 = true;
        D_00730948 = false;
        D_007307E0.q = castKeeper_getActorPosition(cast(), D_007307C4);
        cameraKeeper_select(D_006A5AA0, 0);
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
        D_007308AC = WindowManager_open(m, 4, 16);
        WindowManager_showMessage(m, D_007308AC, "cinema_text", "cinema_saru_221", D_006CA290);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9D50, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_00632748)
            return;
        char *pad = menuKeys;
        Input *input = &pads_states;
        if (!(input->buttons & 2)) {
            if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0)) & D_00730949) {
                sound_play(D_006CA2B0);
                WindowManager_close(m, D_007308AC);
                D_007308AC = -1;
                ButtonHelp_setText(buttonHelp_getInstance(0), 1, "cinema_saru_232", 0, -1.0f);
                ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
                D_00730949 = false;
            } else if (MenuKeys_get(pad, 0) == 5) {
                sound_play(D_006CA2D0);
                D_00730948 = true;
            } else if (MenuKeys_get(pad, 0) == 6) {
                sound_play(D_006CA2F0);
                CinemaState_setNext(cinema(), monkeyScreen_slideMenuIn);
            } else if (MenuKeys_get(pad, 0) == 10) {
                ButtonHelp_toggleText(buttonHelp_getInstance(0));
            }
        }
        if (!D_00730949) {
            castKeeper_setActorPosition(cast(), D_007307C4, D_007307E0.q);
            castKeeper_walkActor(cast(), D_007307C4, 0, 0);
            D_007307E0.q = castKeeper_getActorPosition(cast(), D_007307C4);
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
            cameraKeeper_setPosition(D_006A5AA0, lerp(D_00730850, D_00730860, D_00730870));
            cameraKeeper_setTarget(D_006A5AA0, D_00730840.q);
        } else {
            castKeeper_resetWalkPace(cast());
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        monkeyScreen_poseOthers(D_007308A0);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped())
            CinemaState_setNext(cinema(), monkeyScreen_abort);
        else if (D_00730948)
            CinemaState_setNext(cinema(), monkeyScreen_playAction);
    }
}

} // namespace CinemaFocus
