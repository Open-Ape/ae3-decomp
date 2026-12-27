/* matching device: -mvu0-use-vf1-vf31 enables full-width camera interpolation. */
#include "common.h"
#include "cinema_state.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct MenuManager;
struct CinemaName { s128 name[2]; };

extern "C" {
void WindowManager_construct(MenuManager *);
f32 simd_Vector_get(u128, s32);
u128 simd_Vector_with(u128, s32, f32);
extern MenuManager *windowManager;
}

static inline MenuManager *manager()
{
    if (!windowManager) {
        MenuManager *m = (MenuManager *)_Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

struct Vec4;

/* A lane of a vector: reads shift it down, writes go through the out-of-line setter. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 f);
    void operator=(const ElemRef &other);
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    f32 f;
    /* matching device: retain the EE shift latency and extract the low float word. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 f) { p->q = simd_Vector_with(p->q, i, f); }
inline void ElemRef::operator=(const ElemRef &other)
{
    f32 f = simd_Vector_get(other.p->q, other.i);
    p->q = simd_Vector_with(p->q, i, f);
}

extern "C" {
extern void *D_006A5AA0, *D_006A5AA4;
extern char menuKeys[];
extern u8 D_006326B0;
extern Vec4 D_00730460, D_00730480, D_00730490, D_007304A0;
extern f32 D_007304B0;
extern s32 D_00730450, D_00730474;
/* matching device: pass vectors as u128; the definition uses s128. */
void cameraKeeper_setPosition(void *, u128);
/* matching device: pass vectors as u128; the definition uses s128. */
void cameraKeeper_setTarget(void *, u128);
/* matching device: type the cast as a pointer and the result as unsigned; the definition uses an integer and s128. */
u128 castKeeper_getActorPosition(void *, int);
int ButtonHelp_getLeftSpeed(void *);
int ButtonHelp_getRightSpeed(void *);
/* matching device: pass the display; the definition ignores it. */
int ButtonHelp_isActionOrShoulderPressed(void *);
void ButtonHelp_setKind(void *, int);
void ButtonHelp_toggleText(void *);
void ButtonHelp_setText(void *, int, char *, int, f32);
void CinemaClock_draw(void *, f32, f32, f32);
/* matching device: pass the next callback as a function pointer; the definition stores an integer. */
void CinemaState_setNext(CinemaState *, void (*)(void));
/* matching device: pass the frame; the definition ignores it. */
void cameraScreen_poseCast(int);
int screenFade_isBusy(void);
s32 sound_play(CinemaName *);
/* matching device: use the result as an integer; the definition returns a pointer. */
int MenuKeys_get(void *, int);
int WindowManager_open(MenuManager *, int, int);
/* matching device: type the menu as a pointer; the definition uses an integer. */
void WindowManager_close(MenuManager *, int);
/* matching device: pass the address of the caller's own copy; the definition takes the descriptor by value. */
void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
/* matching device: pass the color as u128; the definition takes an integer vector. */
void WindowManager_setTextSize(MenuManager *, int, u128);
void *buttonHelp_getInstance(int);
}

static inline u8 skipped()
{
    if (D_006326B0)
        return screenFade_isBusy() ^ 1;
    return 0;
}

/* The camera path of the subject and the frames it runs between. */
struct Subject {
    Vec4 from, to;
    s32 start, end;
};

extern "C" {
extern Subject D_00730430;
extern s8 D_00730550;
extern int D_00730580;
extern u8 D_00730558, D_00730560;
extern int D_0073055C;
extern CinemaName D_006C8D50, D_006C8D70, D_006C8D90, D_006C8DB0, D_006C8DD0;
extern char D_006C8B78[], D_006C8B88[], D_006C8DF0[], D_006C8E08[];
void cameraScreen_close(void);
void cameraScreen_chooseStartPlace(void);
void cameraScreen_chooseEndPlace(void);
}

/* Lets the player wind the film to the moment at which the recording ends; it has to be later than the start. */
extern "C" void cameraScreen_chooseEndTime(void)
{
    CinemaName name;
    if (!D_00730550)
        D_00730550 = 1;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        D_00730580 = D_00730450;
        set_clock(D_00730450);
#ifdef VERSION_SCPS_15096
        D_00730558 = 0;
        D_00730560 = 1;
#else
        D_00730560 = 1;
        D_00730558 = 0;
#endif
        D_0073055C = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006C8D50, sizeof(*key));
        WindowManager_showMessage(m, D_0073055C, D_006C8B78, D_006C8DF0, key);
        WindowManager_setTextSize(m, D_0073055C, MakeVec4(0.7f, 0.7f, 0.7f, 0.7f));
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C8B88, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    if (in_phase(cinema(), 0)) {
        void *cast = D_006A5AA4;
        D_00730460.q = castKeeper_getActorPosition(cast, D_00730474);
        D_00730480.q = D_00730460.q;
        D_00730480[1] = D_00730460[1] + 8.0f;
        D_00730490[0] = D_00730460[0];
        D_00730490[1] = D_00730460[1] + 18.0f;
        D_00730490[2] = D_00730460[2] + 30.0f;
        D_007304A0[0] = D_00730460[0];
        D_007304A0[1] = D_00730460[1] + 57.6f;
        D_007304A0[2] = D_00730460[2] + 120.0f;
        if (D_007304B0 <= 0.0f)
            D_007304B0 = 0.0f;
        if (D_007304B0 >= 1.0f)
            D_007304B0 = 1.0f;
        Vec from = (Vec)D_00730490.q;
        Vec delta = (Vec)D_007304A0.q;
        delta = __builtin_mips5900_vsub(15, delta, from, delta);
        delta = __builtin_mips5900_vmulf(15, delta, D_007304B0, delta);
        cameraKeeper_setPosition(D_006A5AA0, (u128)__builtin_mips5900_vadd(15, from, delta, from));
        cameraKeeper_setTarget(D_006A5AA0, D_00730480.q);
    }
    if (in_phase(cinema(), 1)) {
        if (D_006326B0)
            return;
        char *pad = menuKeys;
        if (MenuKeys_get(pad, 0) != 9) {
            if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0)) & D_00730560) {
                name = D_006C8D70;
                sound_play(&name);
                WindowManager_close(m, D_0073055C);
                ButtonHelp_setText(buttonHelp_getInstance(0), 1, D_006C8E08, 0, -1.0f);
                ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
                D_00730560 = 0;
            } else if (MenuKeys_get(pad, 0) == 5) {
                if (D_00730580 != D_00730450) {
                    name = D_006C8D90;
                    sound_play(&name);
                    D_00730558 = 1;
                } else {
                    name = D_006C8DB0;
                    sound_play(&name);
                }
            } else if (MenuKeys_get(pad, 0) == 6) {
                name = D_006C8DD0;
                sound_play(&name);
                CinemaState_setNext(cinema(), cameraScreen_chooseStartPlace);
                set_clock(D_00730450);
            } else if (MenuKeys_get(pad, 0) == 10) {
                ButtonHelp_toggleText(buttonHelp_getInstance(0));
            } else if (!D_00730560) {
                int left = ButtonHelp_getLeftSpeed(buttonHelp_getInstance(0));
                int right = ButtonHelp_getRightSpeed(buttonHelp_getInstance(0));
                if (left > 0) {
                    int next = D_00730580 - left;
                    int first = D_00730450;
                    next = first < next ? next : first;
                    D_00730580 = next;
                    set_clock(next);
                } else if (right > 0) {
                    D_00730580 += right;
                    int last = D_006A59F8->frames - 1;
                    if (D_00730580 >= last)
                        D_00730580 = last;
                    set_clock(D_00730580);
                }
            }
        }
    }
    if (in_phase(cinema(), 2))
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        if (skipped())
            CinemaState_setNext(cinema(), cameraScreen_close);
        cameraScreen_poseCast(D_00730580);
        if (D_00730558) {
            D_00730430.from.q = castKeeper_getActorPosition(D_006A5AA4, D_00730474);
            D_00730430.from[1] = 8.0f;
            D_00730430.end = D_00730580;
            CinemaState_setNext(cinema(), cameraScreen_chooseEndPlace);
        }
    }
}
