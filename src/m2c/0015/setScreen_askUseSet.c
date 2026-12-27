#include "cinema_state.h"
#include "m2c_ee_packed.h"

/* Types inferred from the menu initialization and controller dispatch. */
typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef struct { s128 name[2]; } CinemaName;
typedef union { s128 bits; f32 lane[4]; } Position;

extern MenuManager *windowManager;
extern char menuKeys[];
extern void *D_006A5AAC, *D_006A5AA0, *D_00731184;
extern CinemaName D_006CBC20, D_006CBC40, D_006CBC60, D_006CBC80, D_006CBCA0;
extern char D_006CBCC0[], D_006CBCD0[], D_006CBCE0[];
extern int D_00731188;
extern CinemaChoice *D_007311EC;
extern _Bool D_007311E8;
extern u8 D_007311D4, D_007311D8;
extern f32 D_00649708, D_007311D0;
extern Position D_007311C0;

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
void setScreen_showSetChosen(void);
void setScreen_clearMessage(void);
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
    /* matching device: keep the scalar in t7 through both lane rotations. */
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

/* Asks whether the shown set shall be used for the film; the stick turns the view sideways meanwhile. */
void setScreen_askUseSet(void)
{
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_00731188 = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006CBC20, sizeof(*key));
        WindowManager_showMessage(m, D_00731188, D_006CBCD0, D_006CBCC0, key);
        WindowManager_setTextStays(m, D_00731188, 1);
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_007311EC = item;
        YesNoAnswers_load(item, 16, 1, 0);
        /* matching device: pack the low word of each float into a vector. */
        YesNoAnswers_setOffset(D_007311EC, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_007311EC, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006CBCE0, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 6);
        D_007311E8 = 0;
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad = menuKeys;
        Lane read, write;
        Position point;
        float stick;
        if (MenuKeys_get(pad, 0) == 5) {
            u8 *record;
            name = D_006CBC40;
            sound_play(&name);
            /* matching device: sequence the owner load before the confirmation store. */
            void *owner = *(void *volatile *)&D_006A5AAC;
            *(volatile _Bool *)&D_007311E8 = 1;
            /* matching device: leave s2 free through the choice lookup. */
            preserve_camera_register();
            record = FilmList_getCurrentFilm(owner);
            if (YesNoAnswers_isYes(D_007311EC)) {
                record[0x70] = D_007311D4;
                record[0x80] = 1;
                CinemaState_setNext(cinema(), setScreen_showSetChosen);
            } else {
                record[0x70] = D_007311D8;
                CinemaState_setNext(cinema(), setScreen_clearMessage);
            }
        } else if (MenuKeys_get(pad, 0) == 10) {
            ButtonHelp_toggleText(buttonHelp_getInstance(0));
        } else if (MenuKeys_get(pad, 0) == 6) {
            YesNoAnswers_choose(D_007311EC, 1, 0.2f);
            name = D_006CBC60;
            sound_play(&name);
        } else if (MenuKeys_get(pad, 0) == 3) {
            YesNoAnswers_choose(D_007311EC, 0, 0.2f);
            name = D_006CBC80;
            sound_play(&name);
        } else if (MenuKeys_get(pad, 0) == 4) {
            YesNoAnswers_choose(D_007311EC, 1, 0.2f);
            name = D_006CBCA0;
            sound_play(&name);
        }
        point = D_007311C0;
        stick = D_00649708;
        if ((s32)(stick * 10.0f) == 0) {
            if ((s32)(D_007311D0 * 10.0f) == 0)
                D_007311D0 = 0.0f;
            if (D_007311D0 < 0.0f)
                D_007311D0 += 0.16f;
            else if (D_007311D0 > 0.0f)
                D_007311D0 -= 0.16f;
        } else {
            D_007311D0 += stick * 0.86f;
            if (D_007311D0 >= 24.0f)
                D_007311D0 = 24.0f;
            if (D_007311D0 <= -24.0f)
                D_007311D0 = -24.0f;
        }
        void *actor = shift_x(&point, D_007311D0, &read, &write);
        cameraKeeper_setTarget(actor, point.bits);
    }
    if (in_phase(cinema(), 2)) {
        Layout_setFlags(D_00731184, 8);
        YesNoAnswers_draw(D_007311EC);
    }
    if (in_phase(cinema(), 3)) {
        YesNoAnswers_update(D_007311EC);
        if (D_007311E8) {
            CinemaChoice *item = D_007311EC;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
    }
}
