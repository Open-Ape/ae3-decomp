#ifndef GAME_MENUS_COSTUME_MENU_H
#define GAME_MENUS_COSTUME_MENU_H

/*
 * The choice of a costume during play: a ring of eight places, from which the player picks one with the stick. The bottom place
 * is for going back, the others are the seven costumes. A locked costume shows a question mark and cannot be chosen.
 *
 * costumeMenu_create loads the layouts when a stage begins. costumeMenu_open shows the ring, then CostumeMenuTask_run runs
 * the present step in every frame:
 *   stepOpening   plays a sound, one frame
 *   stepChoosing  reads the stick and the buttons until a costume is accepted or the menu is cancelled
 *   stepClosing   fades out in about five frames; after it costumeMenu_isOpen is false
 * StageDressing_update opens the menu and waits until it is closed. Dress_choose waits for the same and asks costumeMenu_getChosen for
 * the result. The menu does not change the costume.
 *
 * Two numbers are easily confused: a place of the ring (0 to 7, clockwise from the bottom) and the number of a
 * costume (enum Costume). costumeIcons_costumeAtPlace makes the second from the first.
 */

#include "game/menus/parts.h"
#include "game/menus/player_status.h"

/* The places of the ring, clockwise from the bottom. */
enum CostumePlace {
    PLACE_NOWHERE = -1,             /* the stick is not pushed all the way */
    PLACE_RETURN = 0,               /* bottom */
    PLACE_MONK = 1,
    PLACE_HERO = 2,                 /* left */
    PLACE_MONKEY = 3,
    PLACE_KNIGHT = 4,               /* top */
    PLACE_COWBOY = 5,
    PLACE_NINJA = 6,                /* right */
    PLACE_MAGICIAN = 7,
    PLACES = 8
};

/* Two pictures for each costume, which come in while the cursor is at its place: layout "cc_select". */
struct CostumePictures {
    UiLayout *layout;
    s32 figureParts[COSTUME_PLACES];    /* 0x04: by costume: "m_knight" to "m_saru"; 0 is not used */
    s32 textParts[COSTUME_PLACES];      /* 0x24: "t_knight" to "t_saru", probably the names */
};

/* sizeof is 0x44. */

/* A layout and where its animation is. */
struct CostumeLayer {
    UiLayout *layout;
    f32 time, end;                  /* frames */
};

/* What lies around the ring. */
struct CostumeFrame {
    CostumeLayer help;              /* 0x00: "cc_help", played once */
    CostumeLayer icon;              /* 0x0C: "cc_icon", repeated */
};

/* The mark that follows the stick: layout "cc_cus". */
struct CostumeCursor {
    UiLayout *layout;
    f32 x, y;                       /* from the middle of the ring, in parts of the screen */
};

/*
 * The ring of icons: layout "cc_icon_b" for the boy, "cc_icon_g" for the girl. All lists go by the number of the costume; number 0
 * is the picture for going back. Besides its icon a costume has one or two small parts ("knight1", "knight2"), which float
 * around it.
 */
struct CostumeIcons {
    enum { FLOATING_PARTS = 2 };    /* at most, for each costume */

    UiLayout *layout;
    s32 iconParts[COSTUME_PLACES];      /* 0x04: "knight0" */
    s32 questionParts[COSTUME_PLACES];  /* 0x24: "q_knight", for a locked costume */
    s32 baseParts[COSTUME_PLACES];      /* 0x44: "knight_base", the background */
    s32 effectParts[COSTUME_PLACES];    /* 0x64: "fxKnight", only for one that the player has */
    f32 end;                            /* 0x84: of both animations, in frames */
    f32 iconTime;                       /* 0x88: of the layout, the icons and their small parts */
    f32 baseTime;                       /* 0x8C: of the backgrounds, question marks and effects */
    bool isChosen[COSTUME_PLACES];      /* 0x90 */
    f32 iconScale[COSTUME_PLACES];      /* 0x98: goes to 1.4 while it is chosen, else to 1 */
    f32 iconSpeed[COSTUME_PLACES];      /* 0xB8: change in each frame; it becomes smaller by itself */
    f32 partScale[COSTUME_PLACES];      /* 0xD8: the same for the small parts */
    f32 partSpeed[COSTUME_PLACES];      /* 0xF8 */
    f32 angles[COSTUME_PLACES * FLOATING_PARTS];    /* 0x118: radians, where a small part is on its circle */
};

/* sizeof is 0x158. */

/* The entry in the list of what the game does in each frame of a stage. */
struct CostumeMenuTask {
    const void **vtable;
};

extern "C" {
extern UiStep costumeMenu_step;
extern s32 costumeMenu_chosen;                  /* Costume; COSTUME_NONE after going back */
extern bool costumeMenu_isShown;
extern CostumePictures *costumeMenu_pictures;
extern CostumeFrame *costumeMenu_frame;
extern CostumeIcons *costumeMenu_icons;
extern CostumeCursor *costumeMenu_cursor;
extern const s32 costumeIcons_costumeAtPlace[PLACES];

void costumeMenu_create();
void costumeMenu_destroy();
void costumeMenu_open();
void costumeMenu_cancel();
bool costumeMenu_isOpen();
s32 costumeMenu_getChosen();
void costumeMenu_stepOpening();
void costumeMenu_stepChoosing();
void costumeMenu_stepClosing();
CostumeMenuTask *costumeMenu_getTask();

void CostumePictures_construct(CostumePictures *self);
void CostumePictures_setOpacity(CostumePictures *self, s32 place, f32 opacity);

void CostumeFrame_draw(CostumeFrame *self, f32 opacity);

void CostumeIcons_construct(CostumeIcons *self);
void CostumeIcons_reset(CostumeIcons *self);
void CostumeIcons_scaleIcon(CostumeIcons *self, s32 place, bool isChosen);
void CostumeIcons_draw(CostumeIcons *self, f32 opacity);
void CostumeIcons_floatParts(CostumeIcons *self, s32 costume);

s32 CostumeCursor_update(CostumeCursor *self);

void CostumeMenuTask_run(CostumeMenuTask *self);
void CostumeMenuTask_doNothing(CostumeMenuTask *self);
void CostumeMenuTask_destruct(CostumeMenuTask *self);
void CostumeMenuTask_delete(CostumeMenuTask *self);
}

#endif
