#include "cinema_state.h"
#include "m2c_macros.h"

void ButtonHelp_setKind(void *, s32);
void ButtonHelp_toggleText(void *);
void ButtonHelp_setText(void *, s32, const char *, s32, f32);
void CinemaState_setNext(CinemaState *, void (*)(void));
void cinemaMenu_openChoice(void);
s32 *CinemaMenu_getItem(void *, s32);
void CinemaMenu_animate(void *);
s32 CinemaMenu_update(void *);
int CinemaMenu_getActorCommand(void *);
void *MenuKeys_get(void *, s32);
M2C_UNK **buttonHelp_getInstance(s32);

extern M2C_UNK menuKeys;
extern char D_006C74C8[];
extern char D_006C74D8[];
extern char D_006C74E8[];
extern char D_006C74F8[];
extern char D_006C7508[];
extern char D_006C7518[];
extern char D_006C7528[];
extern char D_006C7538[];
extern char D_006C7548[];
extern char D_006C7558[];
extern char D_006C7568[];
extern char D_006C7578[];
extern char D_006C7588[];
extern char D_006C7598[];
extern void *D_0072F338;
extern s32 D_0072F33C;
extern s32 D_0072F350;
extern s32 D_0072F354;
extern s32 D_0072F358;
extern s32 D_0072F35C;
extern s32 D_0072F360;
extern u8 D_0072F364;

/* Lets the player move through the icons of the studio menu and keeps the button help in step with the selected icon
 * until something is chosen. */
void cinemaMenu_choose(void)
{
    if (start(cinema())) {
        /* matching device: retain the order of the two initialization stores. */
        *(volatile s32 *)&D_0072F33C = 0;
        *(volatile s32 *)&D_0072F350 = -1;
        D_0072F354 = M2C_FIELD(CinemaMenu_getItem(D_0072F338, 9), s32 *, 0x24);
        D_0072F358 = M2C_FIELD(CinemaMenu_getItem(D_0072F338, 1), s32 *, 0x24);
        D_0072F35C = CinemaMenu_getActorCommand(D_0072F338);
        D_0072F360 = (s32) M2C_FIELD(D_0072F338, _Bool *, 0x17C);
        D_0072F364 = 1;
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (MenuKeys_get(&menuKeys, 0) == (void *)0xA) {
            ButtonHelp_toggleText(buttonHelp_getInstance(0));
        } else {
            D_0072F33C = CinemaMenu_update(D_0072F338);
        }
    }
    if (in_phase(cinema(), 2)) {
        s32 index;
        D_0072F364 = 0;
        index = M2C_FIELD(D_0072F338, s32 *, 0x16C);
        if (D_0072F350 != index) {
            D_0072F364 = 1;
        }
        D_0072F350 = M2C_FIELD(D_0072F338, s32 *, 0x16C);
        if (D_0072F354 != M2C_FIELD(CinemaMenu_getItem(D_0072F338, 9), s32 *, 0x24)) {
            D_0072F364 = 1;
        }
        D_0072F354 = M2C_FIELD(CinemaMenu_getItem(D_0072F338, 9), s32 *, 0x24);
        if (D_0072F358 != M2C_FIELD(CinemaMenu_getItem(D_0072F338, 1), s32 *, 0x24)) {
            D_0072F364 = 1;
        }
        D_0072F358 = M2C_FIELD(CinemaMenu_getItem(D_0072F338, 1), s32 *, 0x24);
        if (D_0072F35C != CinemaMenu_getActorCommand(D_0072F338)) {
            D_0072F364 = 1;
        }
        D_0072F35C = CinemaMenu_getActorCommand(D_0072F338);
        if (D_0072F360 != M2C_FIELD(D_0072F338, _Bool *, 0x17C)) {
            D_0072F364 = 1;
        }
        D_0072F360 = (s32) M2C_FIELD(D_0072F338, _Bool *, 0x17C);
        if (D_0072F364 != 0) {
            s32 offset;
            if (M2C_FIELD(D_0072F338, _Bool *, 0x17C)) {
                ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
            } else {
                ButtonHelp_setKind(buttonHelp_getInstance(0), 6);
            }
            offset = M2C_FIELD(D_0072F338, s32 *, 0x16C) * 4;
            switch (M2C_FIELD((D_0072F338 + offset), u32 *, 0x144)) {
            case 9:
                if (M2C_FIELD(CinemaMenu_getItem(D_0072F338, 9), s32 *, 0x24) == 0) {
                    ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C74C8, 0, -1.0f);
                } else {
                    ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C74D8, 0, -1.0f);
                }
                break;
            case 1:
                if (M2C_FIELD(CinemaMenu_getItem(D_0072F338, 1), s32 *, 0x24) == 0) {
                    ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C74F8, 0, -1.0f);
                } else {
                    ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C7508, 0, -1.0f);
                }
                break;
            case 2:
                if (M2C_FIELD(D_0072F338, _Bool *, 0x17C)) {
                    switch (CinemaMenu_getActorCommand(D_0072F338)) {
                    case 0:
                        ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C7518, 0, -1.0f);
                        break;
                    case 1:
                        ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C7538, 0, -1.2f);
                        break;
                    case 2:
                        ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C7528, 0, -1.0f);
                        break;
                    }
                } else {
                    ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C7548, 0, -2.0f);
                }
                break;
            case 0:
                ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C74E8, 0, -2.0f);
                break;
            case 3:
                ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C7558, 0, -1.0f);
                break;
            case 4:
                ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C7568, 0, -2.0f);
                break;
            case 6:
                ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C7578, 0, -2.0f);
                break;
            case 7:
                ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C7588, 0, -2.0f);
                break;
            case 8:
                ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C7598, 0, -2.0f);
                break;
            }
        }
        CinemaMenu_animate(D_0072F338);
    }
    if (in_phase(cinema(), 3)) {
        if (D_0072F33C) {
            CinemaState_setNext(cinema(), cinemaMenu_openChoice);
        }
    }
}
