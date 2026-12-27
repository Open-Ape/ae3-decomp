#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef struct { s128 name[2]; } CinemaName;
typedef union { s128 bits; f32 lane[4]; } Position;

extern MenuManager *windowManager;
extern char menuKeys[];
extern void *D_006A5AAC, *D_006A5AA0, *D_00730374;
extern CinemaName D_006C8920, D_006C8940, D_006C8960, D_006C8980, D_006C89A0;
extern char D_006C89C0[], D_006C89D8[], D_006C89E8[];
extern int D_00730378;
extern CinemaChoice *D_007303D4;
extern _Bool D_007303D0;
extern u8 D_007303C4;
extern f32 D_00649708, D_007303C0;
extern Position D_007303B0;

void WindowManager_construct(MenuManager *);
int WindowManager_open(MenuManager *, int, int);
void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
void WindowManager_setTextStays(MenuManager *, int, int);
void YesNoAnswers_construct(CinemaChoice *);
void YesNoAnswers_destruct(CinemaChoice *);
void YesNoAnswers_load(CinemaChoice *, int, int, int);
void YesNoAnswers_setOffset(CinemaChoice *, s128);
void YesNoAnswers_choose(CinemaChoice *, int, float);
int YesNoAnswers_isYes(CinemaChoice *);
void YesNoAnswers_update(CinemaChoice *);
void YesNoAnswers_draw(CinemaChoice *);
void *buttonHelp_getInstance(int);
void ButtonHelp_setText(void *, int, void *, int, float);
void ButtonHelp_setKind(void *, int);
void ButtonHelp_toggleText(void *);
int MenuKeys_get(void *, int);
s32 sound_play(const CinemaName *);
void CinemaState_setNext(CinemaState *, void (*)(void));
u8 *FilmList_getCurrentFilm(void *);
void cameraKeeper_setTarget(void *, s128);
void Layout_setFlags(void *, s32);
void musicScreen_showMusicChosen(void);
void musicScreen_clearMessage(void);
void _ZdlPv(void *);

/* matching device: inline the lazy menu allocation at entry. */
static inline MenuManager *manager(void)
{
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* matching device: align each lane reference to one quadword. */
typedef struct { Position *p; int i; } Lane __attribute__((aligned(16)));

/* matching device: keep the first phase comparison byte-sized. */
static inline u8 in_first_phase(CinemaState *state)
{
    return state->phase == 1;
}

/* matching device: get and set a lane as in simd_Vector_get and simd_Vector_with. */
static inline void *shift_x(Position *p, float step, Lane *r, Lane *w)
{
    void *actor = D_006A5AA0;
    s128 pos = p->bits;
    u128 t;
    f32 f;
    /* matching device: keep the new X bits in t7 while rotating the mask. */
    register m2c_ee_v2di bits asm("t7");
    m2c_ee_v2di mask = (m2c_ee_v2di)(u128)0xFFFFFFFF;

    r->i = 0;
    /* matching device: keep the three delay instructions before the lane shift. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
            : "=r"(t) : "r"(r->i * 4), "r"(pos));
    /* matching device: extract the low word from the rotated vector. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    f += step;
    w->i = 0;
    /* matching device: use only the defined low word of the scalar. */
    asm("pand %0,%1,%2" : "=r"(bits) : "r"(f), "r"(mask));
    /* matching device: keep the three delay instructions before the lane shift. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(bits), "+r"(mask) : "r"(16 - w->i * 4));
    mask = __builtin_mips5900_pnor(mask, (m2c_ee_v2di)(u128)0);
    r->p = p;
    w->p = p;
    w->p->bits = (s128)__builtin_mips5900_por(__builtin_mips5900_pand((m2c_ee_v2di)pos, mask), bits);
    return actor;
}

/* Asks whether the piece should be the film's music, while the stick turns the view; yes stores it in the film. */
void musicScreen_askUseMusic(void)
{
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_00730378 = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006C8920, sizeof(*key));
        WindowManager_showMessage(m, D_00730378, D_006C89D8, D_006C89C0, key);
        WindowManager_setTextStays(m, D_00730378, 1);
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_007303D4 = item;
        YesNoAnswers_load(item, 16, 1, 0);
        /* matching device: pack the low word of each float into a vector. */
        YesNoAnswers_setOffset(D_007303D4, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_007303D4, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C89E8, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 6);
        D_007303D0 = 0;
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad = menuKeys;
        Lane read, write;
        Position point;
        float stick;
        if (MenuKeys_get(pad, 0) == 5) {
            name = D_006C8940;
            sound_play(&name);
            D_007303D0 = 1;
            if (YesNoAnswers_isYes(D_007303D4)) {
                u8 *record = FilmList_getCurrentFilm(D_006A5AAC);
                u8 choice = D_007303C4;
                record[0x83] = 1;
                record[0x71] = choice;
                CinemaState_setNext(cinema(), musicScreen_showMusicChosen);
            } else {
                CinemaState_setNext(cinema(), musicScreen_clearMessage);
            }
        } else if (MenuKeys_get(pad, 0) == 10) {
            ButtonHelp_toggleText(buttonHelp_getInstance(0));
        } else if (MenuKeys_get(pad, 0) == 6) {
            YesNoAnswers_choose(D_007303D4, 1, 0.2f);
            name = D_006C8960;
            sound_play(&name);
        } else if (MenuKeys_get(pad, 0) == 3) {
            YesNoAnswers_choose(D_007303D4, 0, 0.2f);
            name = D_006C8980;
            sound_play(&name);
        } else if (MenuKeys_get(pad, 0) == 4) {
            YesNoAnswers_choose(D_007303D4, 1, 0.2f);
            name = D_006C89A0;
            sound_play(&name);
        }
        point = D_007303B0;
        stick = D_00649708;
        if ((s32)(stick * 10.0f) == 0) {
            if ((s32)(D_007303C0 * 10.0f) == 0)
                D_007303C0 = 0.0f;
            if (D_007303C0 < 0.0f)
                D_007303C0 += 0.16f;
            else if (D_007303C0 > 0.0f)
                D_007303C0 -= 0.16f;
        } else {
            D_007303C0 += stick * 0.86f;
            if (D_007303C0 >= 24.0f)
                D_007303C0 = 24.0f;
            if (D_007303C0 <= -24.0f)
                D_007303C0 = -24.0f;
        }
        void *actor = shift_x(&point, D_007303C0, &read, &write);
        cameraKeeper_setTarget(actor, point.bits);
    }
    if (in_phase(cinema(), 2)) {
        Layout_setFlags(D_00730374, 8);
        YesNoAnswers_draw(D_007303D4);
    }
    if (in_phase(cinema(), 3)) {
        YesNoAnswers_update(D_007303D4);
        if (D_007303D0) {
            CinemaChoice *item = D_007303D4;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
    }
}
