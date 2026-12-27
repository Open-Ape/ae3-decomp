#include "cinema_state.h"

typedef struct { s128 a, b; } Name;
typedef struct {
    u8 pad[0x48];
    s32 begin, index;
    u8 rest[0x10];
} Panel;

extern Panel *D_0073078C;
extern u8 D_00730790, D_00730791;
extern void *D_006A5AAC;
extern Name D_006C99F0, D_006C9A10;
extern char menuKeys[], D_006C9A30[];
extern void screenFade_fromBlack(float);
extern void FilmListMenu_construct(Panel *);
extern void FilmListMenu_load(Panel *, int, int);
extern void FilmSave_watchCard(void *);
extern s32 **buttonHelp_getInstance(int);
extern s32 **filmSave_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void ButtonHelp_toggleText(void *);
extern void *MenuKeys_get(void *, int);
extern int sound_play(Name *);
extern int FilmListMenu_readKeys(Panel *);
extern void FilmList_setCurrent(void *, int);
extern void FilmListMenu_draw(Panel *);
extern void FilmListMenu_update(Panel *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void saveMessages_close(void);
extern void saveMessages_leaveSlotList(void);

extern void FilmSave_setSlot(void *, int);
extern void FilmListMenu_unload(Panel *);
extern void FilmListMenu_destruct(Panel *);
extern void _ZdlPv(void *);

/* Shows the 20 places for films on the memory card and lets the player choose the one to write to. */
void saveMessages_chooseSlot(void)
{
    Name name;
    int on = 1;
    if (start(cinema())) {
        Panel *panel;
        screenFade_fromBlack(0.3f);
        panel = _Znwj(sizeof(Panel));
        FilmListMenu_construct(panel);
        D_0073078C = panel;
        FilmListMenu_load(panel, 2, 15);
        D_00730791 = 0;
        D_00730790 = 0;
        ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C9A30, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
    }
    /* matching device: keep the saved camera register */
    preserve_camera_register();
    cinema();
    if (in_phase(cinema(), 1)) {
        /* matching device: release the state address inside the active phase. */
        release_state_register();
        char *pad = menuKeys;
        if (MenuKeys_get(pad, 0) == (void *)10) {
            ButtonHelp_toggleText(buttonHelp_getInstance(0));
        } else if (MenuKeys_get(pad, 0) == (void *)6) {
            name = D_006C99F0;
            sound_play(&name);
            D_00730790 = ((int)on != 0);
            D_00730791 = ((int)on != 0);
        } else if (FilmListMenu_readKeys(D_0073078C)) {
            name = D_006C9A10;
            sound_play(&name);
            D_00730791 = ((int)on != 0);
        }
    }
    if (in_phase(cinema(), 2))
        FilmListMenu_draw(D_0073078C);
    if (in_phase(cinema(), 3)) {
        /* matching device: switch from the phase pointer to the panel in s1. */
        release_state_register();
        FilmSave_watchCard(filmSave_getInstance(0));
        FilmListMenu_update(D_0073078C);
        if (D_00730791) {
            Panel *panel;
            int index = D_0073078C->begin + D_0073078C->index;
            FilmSave_setSlot(filmSave_getInstance(0), index);
            FilmList_setCurrent(D_006A5AAC, D_0073078C->begin + D_0073078C->index);
            FilmListMenu_unload(D_0073078C);
            panel = D_0073078C;
            if (panel) {
                FilmListMenu_destruct(panel);
                _ZdlPv(panel);
            }
            if (D_00730790)
                CinemaState_setNext(cinema(), saveMessages_close);
            else
                CinemaState_setNext(cinema(), saveMessages_leaveSlotList);
        }
    }
}
