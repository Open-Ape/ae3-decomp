#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;
typedef struct { s16 current, next; } CuePair;

extern MenuManager *windowManager;
extern void *D_006A5AB0;
extern char menuKeys[];
extern CinemaName D_006C9700, D_006C9720, D_006C9740, D_006C9760;
extern char D_006C9780[], D_006C9790[], D_006C95B0[], D_006C95C0[];
extern CuePair D_007306A8;
extern u8 D_00730718;
extern s16 D_0073071A;
extern int D_00730714, D_007306A4;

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
int ButtonHelp_isActionOrShoulderPressed(void *);
void *MenuKeys_get(void *, int);
s32 sound_play(CinemaName *);
void CinemaState_setNext(CinemaState *, void (*)(void));
void CinemaClock_draw(void *, float, float, float);
void captionKeeper_setCaption(void *, int, void *);
void wordScreen_showFrame(int);
void wordScreen_showLineAdded(void);
void wordScreen_typeLine(void);

static inline MenuManager *manager(void)
{
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* Lets the player wind the film to the frame at which the line disappears, at least one second after its start, and
 * then stores the line. */
void wordScreen_chooseLineEnd(void)
{
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        D_0073071A = D_007306A8.current + 60;
        if (D_0073071A >= 899)
            D_0073071A = 899;
        D_007306A8.next = D_0073071A;
        D_00730718 = 1;
        D_00730714 = WindowManager_open(m, 4, 15);
        __builtin_memcpy(key, &D_006C9700, sizeof(*key));
        WindowManager_showMessage(m, D_00730714, D_006C95B0, D_006C9780, key);
        WindowManager_setTextSize(m, D_00730714, m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 0.7f));
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C95C0, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        char *pad = menuKeys;
        int back = ButtonHelp_getLeftSpeed(buttonHelp_getInstance(0));
        int forward = ButtonHelp_getRightSpeed(buttonHelp_getInstance(0));
        if (D_00730718) {
            if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0))) {
                name = D_006C9720;
                sound_play(&name);
                WindowManager_close(m, D_00730714);
                D_00730718 = 0;
                ButtonHelp_setText(buttonHelp_getInstance(0), 1, D_006C9790, 0, -1.0f);
                ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
            }
        } else if (MenuKeys_get(pad, 0) == (void *)5) {
            name = D_006C9740;
            sound_play(&name);
            captionKeeper_setCaption(D_006A5AB0, D_007306A4++, &D_007306A8);
            CinemaState_setNext(cinema(), wordScreen_showLineAdded);
        } else if (MenuKeys_get(pad, 0) == (void *)10) {
            ButtonHelp_toggleText(buttonHelp_getInstance(0));
        } else if (MenuKeys_get(pad, 0) == (void *)6) {
            name = D_006C9760;
            sound_play(&name);
            CinemaState_setNext(cinema(), wordScreen_typeLine);
        } else if (back > 0) {
            D_007306A8.next -= back;
            if (D_007306A8.next <= D_007306A8.current + 60)
                D_007306A8.next = D_007306A8.current + 60;
            if (D_007306A8.next >= 899)
                D_007306A8.next = 899;
        } else if (forward > 0) {
            D_007306A8.next += forward;
            if (D_007306A8.next >= 899)
                D_007306A8.next = 899;
        }
    }
    if (in_phase(cinema(), 2))
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        int frame;
        wordScreen_showFrame(D_007306A8.next);
        frame = D_007306A8.next;
        set_clock(frame);
    }
}
