#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *windowManager;
extern char menuKeys[];
extern CinemaName D_006C95D0, D_006C9610, D_006C9630, D_006C95F0, D_006C9650, D_006C9670;
extern char D_006C9690[], D_006C96A0[], D_006C95B0[], D_006C95C0[];
extern s16 D_007306A8, D_007306AA;
extern u8 D_00730708;
extern int D_00730704, D_0073070C;

void WindowManager_construct(MenuManager *);
int WindowManager_open(MenuManager *, int, int);
void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
void WindowManager_setTextSize(MenuManager *, int, s128);
void WindowManager_close(MenuManager *, int);
s32 **buttonHelp_getInstance(int);
void ButtonHelp_setText(void *, int, void *, int, float);
void ButtonHelp_setKind(void *, int);
void ButtonHelp_toggleText(void *);
int ButtonHelp_getLeftSpeed(void *);
int ButtonHelp_getRightSpeed(void *);
void *MenuKeys_get(void *, int);
s32 sound_play(CinemaName *);
void CinemaState_setNext(CinemaState *, void (*)(void));
void CinemaClock_draw(void *, float, float, float);
void wordScreen_showFrame(int);
void wordScreen_typeLine(void);
void wordScreen_close(void);

static inline MenuManager *manager(void)
{
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* Lets the player wind the film to the frame, 60 per second, at which the next spoken line shall begin. */
void wordScreen_chooseLineStart(void)
{
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        int frame;
        D_00730708 = 1;
        D_00730704 = WindowManager_open(m, 4, 15);
        __builtin_memcpy(key, &D_006C95D0, sizeof(*key));
        WindowManager_showMessage(m, D_00730704, D_006C95B0, D_006C9690, key);
        WindowManager_setTextSize(m, D_00730704, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C95C0, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        frame = D_007306A8;
        set_clock(frame);
        D_0073070C = frame;
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        char *pad = menuKeys;
        int back = ButtonHelp_getLeftSpeed(buttonHelp_getInstance(0));
        int forward = ButtonHelp_getRightSpeed(buttonHelp_getInstance(0));
        if (D_00730708) {
            if (MenuKeys_get(pad, 0) == (void *)5) {
                name = D_006C95F0;
                sound_play(&name);
                WindowManager_close(m, D_00730704);
                D_00730708 = 0;
                ButtonHelp_setText(buttonHelp_getInstance(0), 1, D_006C96A0, 0, -1.0f);
                ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
            } else if (MenuKeys_get(pad, 0) == (void *)6) {
                name = D_006C9610;
                sound_play(&name);
                WindowManager_close(m, D_00730704);
                D_00730708 = 0;
                ButtonHelp_setText(buttonHelp_getInstance(0), 1, D_006C96A0, 0, -1.0f);
                ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
            } else if ((MenuKeys_get(pad, 0) == (void *)7) |
                       (MenuKeys_get(pad, 0) == (void *)8)) {
                name = D_006C9630;
                sound_play(&name);
                WindowManager_close(m, D_00730704);
                D_00730708 = 0;
                ButtonHelp_setText(buttonHelp_getInstance(0), 1, D_006C96A0, 0, -1.0f);
                ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
            }
        } else if (MenuKeys_get(pad, 0) == (void *)5) {
            name = D_006C9650;
            sound_play(&name);
            D_007306A8 = D_0073070C;
            CinemaState_setNext(cinema(), wordScreen_typeLine);
        } else if (MenuKeys_get(pad, 0) == (void *)10) {
            ButtonHelp_toggleText(buttonHelp_getInstance(0));
        } else if (MenuKeys_get(pad, 0) == (void *)6) {
            name = D_006C9670;
            sound_play(&name);
            CinemaState_setNext(cinema(), wordScreen_close);
        } else if (back > 0) {
            D_0073070C -= back;
            if (D_0073070C <= D_007306AA)
                D_0073070C = D_007306AA;
        } else if (forward > 0) {
            D_0073070C += forward;
            if (D_0073070C >= 899)
                D_0073070C = 899;
        }
    }
    if (in_phase(cinema(), 2))
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        int frame;
        wordScreen_showFrame(D_0073070C);
        frame = D_0073070C;
        set_clock(frame);
    }
}
