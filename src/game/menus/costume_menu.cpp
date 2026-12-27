/*
 * The choice of a costume during play: a ring of icons and a cursor that follows the stick.
 * include/game/menus/costume_menu.h describes how it is used.
 */
#include "game/menus/costume_menu.h"
#include "game/menus/gadget_buttons.h"

struct LayoutLoader { u8 unused; };     /* finds the layouts in the files of the menus */
struct Random;
using simd::Floats;

extern "C" {
extern bool D_00635548;                 /* the menus do nothing at the moment */
extern PadState pads_states;
extern PlayerStatus playerStatus;
extern LayoutLoader *boss_cutinLoader;        /* made when it is first needed */
extern Random gameRandom;

extern f32 costumeMenu_pictureOpacity[PLACES];
extern s32 costumeMenu_openingSound;    /* its handle, to stop it */
extern f32 costumeMenu_closingOpacity, costumeMenu_openingOpacity, costumeMenu_unusedOpacity, costumeMenu_cursorOpacity;
extern s32 costumeMenu_lastPlace;       /* of the frame before */
extern f32 costumeCursor_stickX, costumeCursor_stickY;      /* -1 to 1, y grows downwards */
extern char costumeIcons_partName[];
extern const char costumeIcons_partFormat[];      /* "%s%d" */

extern s8 costumeMenuTask_isMade;
extern CostumeMenuTask costumeMenuTask;
extern const void *CostumeMenuTask_vtable[];
extern const void *SceneProcess_vtable[];        /* the table of the base class of all such tasks */

/* names of parts, by costume */
extern const char *costumePictures_figureParts[COSTUME_PLACES], *costumePictures_textParts[COSTUME_PLACES];
extern const char *costumeIcons_iconParts[COSTUME_PLACES], *costumeIcons_questionParts[COSTUME_PLACES];
extern const char *costumeIcons_baseParts[COSTUME_PLACES], *costumeIcons_effectParts[COSTUME_PLACES];
extern const char *costumeIcons_partPrefixes[COSTUME_PLACES];       /* "knight"; the number of the part follows */
extern const s32 costumeIcons_partCountsBoy[COSTUME_PLACES], costumeIcons_partCountsGirl[COSTUME_PLACES];
/* how far the small parts float: [part][costume], 0 to 1 */
extern const f32 costumeIcons_floatWidthsBoy[][COSTUME_PLACES], costumeIcons_floatWidthsGirl[][COSTUME_PLACES];
extern const f32 costumeIcons_floatHeightsBoy[][COSTUME_PLACES], costumeIcons_floatHeightsGirl[][COSTUME_PLACES];

extern const simd::Octaword costumeMenu_openSound;      /* "COM3_NSYS_Henshin_Icon_show" */
extern const simd::Octaword costumeMenu_moveSound;      /* "COM2_SYS_GaChaMeka_fukidashi" */
extern const simd::Octaword costumeMenu_acceptSound;    /* "COM3_NSYS_OK" */
extern const simd::Octaword costumeMenu_lockedSound;    /* "COM2_SYS_Buzzer" */
extern const simd::Octaword costumeMenu_cancelSound;    /* "COM3_NSYS_Cansel" */

void _ZdlPv(void *);
void atexit(void (*)());         /* atexit */
s32 sprintf(char *, const char *, ...);
double sin(double);
double cos(double);
f32 atan2f(f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
f32 Vector_dot(Floats, Floats);      /* scalar product */

s32 sound_play(const simd::Octaword &name);         /* plays a sound, returns its handle */
void sound_stop(s32 sound, u8);              /* stops it */
s32 SHandle_isAlive(s32 handle);                  /* does it still exist? Only the lowest byte counts */
s32 Random_int(Random *, s32 low, s32 high);

/* steps, see parts.h */
void StepRunner_construct(UiStep *);           /* constructor */
void StepRunner_destruct(UiStep *);           /* destructor */
void StepRunner_run(UiStep *);
void StepRunner_start(UiStep *, void (*)());
void StepRunner_change(UiStep *, void (*)());
void StepRunner_stop(UiStep *);

/* layouts, see parts.h */
LayoutLoader *getLayoutFinder();          /* the same as getLoader */
void Layout_construct(UiLayout *);         /* sets all to 0, as newLayout does */
void *LayoutFinder_find(LayoutLoader *, const char *name, const char *file, const char *node);
void Layout_visitPictures(UiLayout *);
void Layout_setFile(UiLayout *, void *data);
void Layout_clear(UiLayout *);
void Layout_createSprites(UiLayout *, s32 layer);
s32 Layout_findPictureOrFirst(UiLayout *, const char *name);
void Layout_setFlags(UiLayout *, s32 flags);
void Layout_setPictureFlags(UiLayout *, s32 part, s32 flags);
void Layout_clearFlags(UiLayout *, s32 flags);
void Layout_clearPictureFlags(UiLayout *, s32 part, s32 flags);
void Layout_setOpacity(UiLayout *, f32 opacity, u8);
void Layout_setPictureOpacity(UiLayout *, s32 part, u8, f32 opacity);
void Layout_setPictureCornerColor(UiLayout *, s32 part, s32 corner, u8 isFraction, f32 r, f32 g, f32 b);   /* the color of a corner */
void Layout_applyPictureCornerColors(UiLayout *, s32 part);                               /* shows these colors */
void Layout_setOffset(UiLayout *, f32 x, f32 y);
void Layout_setPictureOffset(UiLayout *, s32 part, f32 x, f32 y);
void Layout_setFrame(UiLayout *, f32 time);
void Layout_setPictureFrame(UiLayout *, s32 part, f32 time);                     /* all animations of a part */
void Layout_setPictureScaleFrame(UiLayout *, s32 part, f32 time, f32 scaleX, f32 scaleY); /* the scale at a time, times two factors */
void Layout_setPictureScale(UiLayout *, s32 part, f32 scaleX, f32 scaleY);
}

/* of the sprites */
enum { PICTURE_LAYER = 4, ICON_LAYER = 5 };

/* ---- Helpers --------------------------------------------------------------------------------------------------------- */

static inline LayoutLoader *getLoader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new LayoutLoader;
    return boss_cutinLoader;
}

static inline UiLayout *newLayout()
{
    UiLayout *layout = new UiLayout;
    layout->data = 0;
    layout->parts = 0;
    layout->partData = 0;
    layout->pad0C[0] = 0;
    layout->pad0C[1] = 0;
    layout->pad0C[2] = 0;
    return layout;
}

static inline void loadLayout(UiLayout *layout, LayoutLoader *loader, const char *name, s32 layer)
{
    Layout_setFile(layout, LayoutFinder_find(loader, name, "/static", "ui_static"));
    Layout_createSprites(layout, layer);
}

static inline void freeLayout(UiLayout *&slot)
{
    Layout_clear(slot);
    UiLayout *layout = slot;
    if (layout) {
        Layout_clear(layout);
        _ZdlPv(layout);
    }
}

template <class Part> static inline void deletePart(Part *part)
{
    if (part) {
        freeLayout(part->layout);
        _ZdlPv(part);
    }
}

static inline bool wasPressed(u32 button) { return pads_states.pressed & button; }

static inline void drawPictures(CostumePictures *pictures, f32 opacity)
{
    Layout_setFlags(pictures->layout, SPRITE_ONCE);
    Layout_setOpacity(pictures->layout, opacity, 0);
}

static inline s32 floatingPartCount(s32 costume)
{
    return (playerStatus.character == PLAYER_BOY ? costumeIcons_partCountsBoy : costumeIcons_partCountsGirl)[costume];
}

/* The small part of a costume with this number, from 1. */
static inline s32 findFloatingPart(CostumeIcons *icons, s32 costume, s32 number)
{
    sprintf(costumeIcons_partName, costumeIcons_partFormat, costumeIcons_partPrefixes[costume], number);
    return Layout_findPictureOrFirst(icons->layout, costumeIcons_partName);
}

/* ---- The menu -------------------------------------------------------------------------------------------------------- */

/* The last step: everything fades out. The last call makes the menu ready to be opened again. */
void costumeMenu_stepClosing()
{
    if (!costumeMenu_step.isStarted) {
        sound_stop(costumeMenu_openingSound, 1);
        costumeMenu_closingOpacity = 1.0f;
        costumeMenu_step.isStarted = true;
    }

    if (costumeMenu_closingOpacity <= 0.2f) {
        costumeMenu_closingOpacity = 0.0f;
        Layout_clearFlags(costumeMenu_cursor->layout, SPRITE_ALWAYS);
        costumeMenu_isShown = false;
        StepRunner_change(&costumeMenu_step, costumeMenu_stepOpening);
    } else {
        costumeMenu_closingOpacity -= 0.2f;
    }

    s32 i = 1;
    CostumeIcons_draw(costumeMenu_icons, costumeMenu_closingOpacity);
    CostumeFrame_draw(costumeMenu_frame, costumeMenu_closingOpacity);
    drawPictures(costumeMenu_pictures, costumeMenu_closingOpacity);
    for (; i < PLACES; i++) {
        if (costumeMenu_pictureOpacity[i] <= 0.0f)
            costumeMenu_pictureOpacity[i] = 0.0f;
        else
            costumeMenu_pictureOpacity[i] -= 0.1f;
        CostumePictures_setOpacity(costumeMenu_pictures, i, costumeMenu_pictureOpacity[i]);
    }
}

/*
 * The player chooses. CIRCLE, CROSS or R3 accept the place under the cursor: the step ends if the player has that costume, else a
 * buzzer sounds. At the bottom place it always ends, without a costume. With the stick at rest the number is 0 as well; the game
 * always marks number 0 as owned, so the menu closes there too. SQUARE or TRIANGLE leave without a costume.
 */
void costumeMenu_stepChoosing()
{
    simd::Octaword sound;

    if (!costumeMenu_step.isStarted) {
        costumeMenu_frame->help.time = 0;
        costumeMenu_frame->icon.time = 0;
        CostumeIcons_reset(costumeMenu_icons);
        CostumeCursor *cursor = costumeMenu_cursor;
        Layout_setFlags(cursor->layout, SPRITE_ALWAYS);
        f32 zero = 0.0f;
        cursor->y = zero;
        cursor->x = zero;
        s32 i = 0;
        costumeMenu_lastPlace = CostumeCursor_update(costumeMenu_cursor);
        do {
            costumeMenu_pictureOpacity[i++] = 0.0f;
        } while (i < PLACES);
        costumeMenu_openingOpacity = 0.001f;
        costumeMenu_unusedOpacity = 0.001f;
        costumeMenu_cursorOpacity = 1.0f;
        if (GadgetButtons_getReelState(gadgetButtons_instance) != 0)
            GadgetButtons_closeReel(gadgetButtons_instance, 1);
        costumeMenu_step.isStarted = true;
    }

    CostumeFrame_draw(costumeMenu_frame, 1.0f);
    f32 opacity = costumeMenu_openingOpacity;
    drawPictures(costumeMenu_pictures, opacity);
    if (!D_00635548) {
        /* matching device: keep the first product in f1 across the second load. */
        register f32 next asm("$f1") = costumeMenu_openingOpacity * 1.24f;
        f32 nextUnused = costumeMenu_unusedOpacity;
        f32 rate = 1.86f;
        /* matching device: next = min(next, 1) and nextUnused *= rate, in the order of retail. */
        asm("min.s %0,%2,%0\n\tmul.s %1,%1,%3" : "+f"(next), "+f"(nextUnused) : "f"(1.0f), "f"(rate));
        costumeMenu_openingOpacity = next;
        /* matching device: nextUnused = min(nextUnused, 1), after the first store. */
        asm("min.s %0,%1,%0" : "+f"(nextUnused) : "f"(1.0f), "m"(costumeMenu_openingOpacity));
        costumeMenu_unusedOpacity = nextUnused;
    }

    s32 place = CostumeCursor_update(costumeMenu_cursor);
    if (costumeMenu_lastPlace != place) {
        sound = costumeMenu_moveSound;
        sound_play(sound);
    }
    costumeMenu_lastPlace = place;

    s32 i = 0;
    do {
        if (!D_00635548) {
            if (i == place) {
                /* matching device: the loop index is the argument below, not the place that is equal to it. */
                asm volatile("" : : "r"(i));
                f32 raised = 1.0f;
                f32 *shown = &costumeMenu_pictureOpacity[place];
                f32 present = *shown;
                if (!(present >= 1.0f))
                    raised = present + 0.1f;
                *shown = raised;
                CostumeIcons_scaleIcon(costumeMenu_icons, i, true);
            } else {
                f32 lowered = 0.0f;
                f32 *hidden = &costumeMenu_pictureOpacity[i];
                f32 present = *hidden;
                if (!(present <= 0.0f))
                    lowered = present - 0.1f;
                *hidden = lowered;
                CostumeIcons_scaleIcon(costumeMenu_icons, i, false);
            }
        }
        if (i != PLACE_RETURN)
            CostumePictures_setOpacity(costumeMenu_pictures, i, costumeMenu_pictureOpacity[i]);
        i++;
    } while (i < PLACES);
    CostumeIcons_draw(costumeMenu_icons, 1.0f);

    /* The cursor disappears while it is at a place. */
    if (!D_00635548) {
        if (place == PLACE_NOWHERE) {
            if (costumeMenu_cursorOpacity >= 1.0f)
                costumeMenu_cursorOpacity = 1.0f;
            else
                costumeMenu_cursorOpacity += 0.1f;
        } else if (costumeMenu_cursorOpacity <= 0.0f) {
            costumeMenu_cursorOpacity = 0.0f;
        } else {
            costumeMenu_cursorOpacity -= 0.1f;
        }
    }
    f32 cursorOpacity = costumeMenu_cursorOpacity;
    Layout_setOpacity(costumeMenu_cursor->layout, cursorOpacity, 0);

    if (!D_00635548) {
        if (wasPressed(PAD_CIRCLE) | wasPressed(PAD_CROSS) | wasPressed(PAD_R3)) {
            sound = costumeMenu_acceptSound;
            sound_play(sound);
            switch (place) {
            case PLACE_RETURN:
                costumeMenu_chosen = COSTUME_NONE;
                StepRunner_change(&costumeMenu_step, costumeMenu_stepClosing);
                break;
            case PLACE_MONK:
                costumeMenu_chosen = COSTUME_MONK;
                break;
            case PLACE_HERO:
                costumeMenu_chosen = COSTUME_HERO;
                break;
            case PLACE_MONKEY:
                costumeMenu_chosen = COSTUME_MONKEY;
                break;
            case PLACE_KNIGHT:
                costumeMenu_chosen = COSTUME_KNIGHT;
                break;
            case PLACE_COWBOY:
                costumeMenu_chosen = COSTUME_COWBOY;
                break;
            case PLACE_NINJA:
                costumeMenu_chosen = COSTUME_NINJA;
                break;
            case PLACE_MAGICIAN:
                costumeMenu_chosen = COSTUME_MAGICIAN;
                break;
            default:
                costumeMenu_chosen = COSTUME_NONE;
                break;
            }
            const PlayerStatus *status = &playerStatus;
            s32 offset = costumeMenu_chosen * 4;
            /* matching device: keep the address of the status and the offset of the list apart. */
            asm("" : "+r"(status));
            status = (const PlayerStatus *)((u32)status + offset);
            if (status->items.costumes.state[0] != ITEM_OWNED) {        /* costumes[costumeMenu_chosen] */
                sound = costumeMenu_lockedSound;
                sound_play(sound);
            } else {
                StepRunner_change(&costumeMenu_step, costumeMenu_stepClosing);
            }
        } else if (wasPressed(PAD_SQUARE) | wasPressed(PAD_TRIANGLE)) {
            sound = costumeMenu_cancelSound;
            sound_play(sound);
            costumeMenu_chosen = COSTUME_NONE;
            StepRunner_change(&costumeMenu_step, costumeMenu_stepClosing);
        }
    }
}

/* The first step. It keeps the handle of its sound, because the menu may close before the sound ends. */
void costumeMenu_stepOpening()
{
    simd::Octaword sound = costumeMenu_openSound;
    costumeMenu_openingSound = sound_play(sound);
    StepRunner_change(&costumeMenu_step, costumeMenu_stepChoosing);
}

/* Called when a stage begins. The menu stays closed. */
void costumeMenu_create()
{
    u32 size = sizeof(CostumePictures);
    /* matching device: the size comes before the addresses that several calls share. */
    asm("" : "+r"(size));
    /* matching device: save ra before the other registers. */
    asm("" ::: "ra");
    void *made = ::operator new(size);
    /* matching device: separates the allocation from the call. */
    while (0) {}
    CostumePictures_construct((CostumePictures *)made);
    costumeMenu_pictures = (CostumePictures *)made;
    made = ::operator new(sizeof(CostumeIcons));
    CostumeIcons_construct((CostumeIcons *)made);
    costumeMenu_icons = (CostumeIcons *)made;

    CostumeFrame *frame = new CostumeFrame;
    UiLayout *layout = newLayout();
    frame->help.layout = layout;
    loadLayout(layout, getLayoutFinder(), "cc_help", ICON_LAYER);
    Layout_clearFlags(frame->help.layout, SPRITE_SHOWN);
    Layout_visitPictures(frame->help.layout);
    frame->help.end = frame->help.layout->data->length - 1.0f;
    frame->help.time = 0;

    layout = (UiLayout *)::operator new(sizeof(UiLayout));
    Layout_construct(layout);
    frame->icon.layout = layout;
    loadLayout(layout, getLayoutFinder(), "cc_icon", ICON_LAYER);
    Layout_clearFlags(frame->icon.layout, SPRITE_SHOWN);
    Layout_visitPictures(frame->icon.layout);
    frame->icon.end = frame->icon.layout->data->length - 1.0f;
    frame->icon.time = 0;
    costumeMenu_frame = frame;

    CostumeCursor *cursor = new CostumeCursor;
    layout = newLayout();
    cursor->layout = layout;
    loadLayout(layout, getLoader(), "cc_cus", PICTURE_LAYER);
    Layout_clearFlags(cursor->layout, SPRITE_ALWAYS);
    costumeMenu_cursor = cursor;
    StepRunner_start(&costumeMenu_step, costumeMenu_stepOpening);
}

/* Called when the stage ends. */
void costumeMenu_destroy()
{
    deletePart(costumeMenu_pictures);
    deletePart(costumeMenu_icons);
    CostumeFrame *frame = costumeMenu_frame;
    if (frame) {
        freeLayout(frame->help.layout);
        freeLayout(frame->icon.layout);
        _ZdlPv(frame);
    }
    deletePart(costumeMenu_cursor);
    StepRunner_stop(&costumeMenu_step);
}

/* The next call of CostumeMenuTask_run plays the sound, the ring is drawn from the call after it. */
void costumeMenu_open()
{
    costumeMenu_isShown = true;
}

/* Closes the menu at once, without fading and without setting costumeMenu_chosen. The game does so for the message
 * "cancelDress" (StageDressing_update) and, except in the Japanese version, in PlayerDie_wait. */
void costumeMenu_cancel()
{
    Layout_clearFlags(costumeMenu_cursor->layout, SPRITE_ALWAYS);
    costumeMenu_isShown = false;
    if (SHandle_isAlive(costumeMenu_openingSound) & 0xFF)
        sound_stop(costumeMenu_openingSound, 1);
    StepRunner_change(&costumeMenu_step, costumeMenu_stepOpening);
}

bool costumeMenu_isOpen()
{
    return costumeMenu_isShown;
}

/* The costume that was chosen last; COSTUME_NONE if the player went back. Valid when the menu has closed by itself. */
s32 costumeMenu_getChosen()
{
    return costumeMenu_chosen;
}

/* ---- Made by the compiler: the task object and the variables of this file -------------------------------------------- */

extern "C" {
void costumeMenu_destructTask();
void costumeMenu_initStatics(s32 isStart, s32 priority);
void costumeMenu_construct_globals();
void costumeMenu_destruct_globals();
}

/* The task for the list of what the game does in each frame of a stage; made in the first call. */
CostumeMenuTask *costumeMenu_getTask()
{
    if (!costumeMenuTask_isMade) {
        costumeMenuTask.vtable = CostumeMenuTask_vtable;
        costumeMenuTask_isMade = true;
        atexit(costumeMenu_destructTask);
    }
    return &costumeMenuTask;
}

void costumeMenu_initStatics(s32 isStart, s32 priority)
{
    s32 otherPriority = priority ^ 0xFFFF;
    if ((otherPriority | (isStart ^ 1)) == 0) {         /* isStart == 1 && priority == 0xFFFF */
        StepRunner_construct(&costumeMenu_step);
        costumeMenu_openingSound = 0;
    }
    if ((otherPriority | isStart) == 0)                 /* isStart == 0 && priority == 0xFFFF */
        StepRunner_destruct(&costumeMenu_step);
}

void costumeMenu_destructTask()
{
    CostumeMenuTask_destruct(&costumeMenuTask);
}

void costumeMenu_construct_globals()
{
    costumeMenu_initStatics(1, 0xFFFF);
}

void costumeMenu_destruct_globals()
{
    costumeMenu_initStatics(0, 0xFFFF);
}

/* ---- CostumePictures ------------------------------------------------------------------------------------------------- */

/* Called when a stage begins. */
void CostumePictures_construct(CostumePictures *self)
{
    UiLayout *layout = newLayout();
    self->layout = layout;
    loadLayout(layout, getLoader(), "cc_select", PICTURE_LAYER);
    Layout_clearFlags(self->layout, SPRITE_SHOWN);
    Layout_visitPictures(self->layout);
    /* matching device: do-while; a for loop gives the same steps with other registers. */
    s32 i = 1;
    do {
        s32 *parts = self->figureParts;     /* textParts follows it */
        parts[i] = Layout_findPictureOrFirst(self->layout, costumePictures_figureParts[i]);
        parts[i + COSTUME_PLACES] = Layout_findPictureOrFirst(self->layout, costumePictures_textParts[i]);
        i++;
    } while (i < COSTUME_PLACES);
    /* These four are mirrored. */
    Layout_setPictureScale(self->layout, self->figureParts[COSTUME_KNIGHT], -1.0f, 1.0f);
    Layout_setPictureScale(self->layout, self->figureParts[COSTUME_COWBOY], -1.0f, 1.0f);
    Layout_setPictureScale(self->layout, self->figureParts[COSTUME_NINJA], -1.0f, 1.0f);
    Layout_setPictureScale(self->layout, self->figureParts[COSTUME_MAGICIAN], -1.0f, 1.0f);
}

/* matching device: a macro, so that the second call can become a jump. */
#define SET_PICTURE_OPACITY(costume) \
    { \
        if (status->items.costumes[costume] != ITEM_OWNED) \
            opacity = 0.0f; \
        Layout_setPictureOpacity(self->layout, self->figureParts[costume], 0, opacity); \
        Layout_setPictureOpacity(self->layout, self->textParts[costume], 0, opacity); \
    }

/* How visible the pictures of the costume at a place of the ring are. Those of a locked one stay invisible. */
void CostumePictures_setOpacity(CostumePictures *self, s32 place, f32 opacity)
{
    const PlayerStatus *status = &playerStatus;
    switch (place) {
    case PLACE_MONK:
        SET_PICTURE_OPACITY(COSTUME_MONK)
        return;
    case PLACE_HERO:
        SET_PICTURE_OPACITY(COSTUME_HERO)
        return;
    case PLACE_MONKEY:
        SET_PICTURE_OPACITY(COSTUME_MONKEY)
        return;
    case PLACE_KNIGHT:
        SET_PICTURE_OPACITY(COSTUME_KNIGHT)
        return;
    case PLACE_COWBOY:
        SET_PICTURE_OPACITY(COSTUME_COWBOY)
        return;
    case PLACE_NINJA:
        SET_PICTURE_OPACITY(COSTUME_NINJA)
        return;
    case PLACE_MAGICIAN:
        SET_PICTURE_OPACITY(COSTUME_MAGICIAN)
        return;
    }
}

/* ---- CostumeFrame ---------------------------------------------------------------------------------------------------- */

/* Draws both layouts and moves them on by a frame: the help stops at its end, the other one begins again. */
void CostumeFrame_draw(CostumeFrame *self, f32 opacity)
{
    Layout_setFlags(self->help.layout, SPRITE_ONCE);
    Layout_setOpacity(self->help.layout, opacity, 0);
    Layout_setFrame(self->help.layout, self->help.time);
    if (self->help.end <= self->help.time)
        self->help.time = self->help.end;
    else
        self->help.time += 1.0f;

    Layout_setFlags(self->icon.layout, SPRITE_ONCE);
    Layout_setOpacity(self->icon.layout, opacity, 0);
    Layout_setFrame(self->icon.layout, self->icon.time);
    if (self->icon.end <= self->icon.time)
        self->icon.time = 0.0f;
    else
        self->icon.time += 1.0f;
}

/*
 * matching device: the object as it looks from 8 bytes further on. Retail reaches the lists of floats from there; with the fields of
 * CostumeIcons the additions come in another order.
 */
struct ShiftedIcons {
    u8 pad00[0x90];
    f32 iconScale[COSTUME_PLACES], iconSpeed[COSTUME_PLACES];
    f32 partScale[COSTUME_PLACES], partSpeed[COSTUME_PLACES];
    f32 angles[COSTUME_PLACES][CostumeIcons::FLOATING_PARTS];
};

static inline ShiftedIcons *shifted(CostumeIcons *self) { return (ShiftedIcons *)((u8 *)self + 8); }

/* matching device: the parts of a costume, reached from iconParts with the index first in the sum. */
enum { ICON = 0 * COSTUME_PLACES, QUESTION = 1 * COSTUME_PLACES, BASE = 2 * COSTUME_PLACES, EFFECT = 3 * COSTUME_PLACES };

static inline s32 *partsOf(CostumeIcons *self, s32 costume)
{
    s32 *icons = self->iconParts;
    return (s32 *)(costume * 4 + (u32)icons);
}

/* matching device: CostumeIcons::angles[i], with the index first in the sum. */
static inline f32 &angleOf(CostumeIcons *self, s32 i) { return ((ShiftedIcons *)(i * 4 + (u32)shifted(self)))->angles[0][0]; }

/* matching device: iconSpeed[i] and partSpeed[i], with the object first in the sum. Retail tests the address of isChosen before each
 * store, although it is never 0; probably a part of the class was an object of its own. */
static inline CostumeIcons *stepped(CostumeIcons *self, s32 i) { return (CostumeIcons *)((f32 *)self + i); }

static inline void setIconSpeed(CostumeIcons *self, s32 i, f32 speed)
{
    if (self->isChosen)
        stepped(self, i)->iconSpeed[0] = speed;
    else
        stepped(self, i)->iconSpeed[0] = 0.18f;
}

static inline void setPartSpeed(CostumeIcons *self, s32 i, f32 speed)
{
    if (self->isChosen)
        stepped(self, i)->partSpeed[0] = speed;
    else
        stepped(self, i)->partSpeed[0] = 0.18f;
}

/* ---- CostumeIcons ---------------------------------------------------------------------------------------------------- */

/* The four corners of a background: the color itself at the first one (probably the upper left), half of it at the opposite one. Above
 * 1.0 it is brighter than the picture. */
#define COLOR_OWNED(part, r, g, b) \
    { \
        Layout_setPictureCornerColor(self->layout, part, 0, 1, r, g, b); \
        Layout_setPictureCornerColor(self->layout, part, 1, 1, (r) * 0.8f, (g) * 0.8f, (b) * 0.8f); \
        Layout_setPictureCornerColor(self->layout, part, 2, 1, (r) * 0.8f, (g) * 0.8f, (b) * 0.8f); \
        Layout_setPictureCornerColor(self->layout, part, 3, 1, (r) * 0.5f, (g) * 0.5f, (b) * 0.5f); \
    }

/* The same shades of violet for all locked costumes. */
#define COLOR_LOCKED(part) \
    { \
        Layout_setPictureCornerColor(self->layout, part, 0, 1, 0.79999995f, 0.74901956f, 0.8823529f); \
        Layout_setPictureCornerColor(self->layout, part, 1, 1, 0.9568627f, 0.93725485f, 0.97647053f); \
        Layout_setPictureCornerColor(self->layout, part, 2, 1, 0.38039213f, 0.3490196f, 0.572549f); \
        Layout_setPictureCornerColor(self->layout, part, 3, 1, 0.90196073f, 0.83921564f, 0.9568627f); \
    }

#define COLOR_BASE(costume, r, g, b) \
    { \
        if (status->items.costumes[costume] == ITEM_OWNED) \
            COLOR_OWNED(self->baseParts[costume], r, g, b) \
        else \
            COLOR_LOCKED(self->baseParts[costume]) \
        Layout_applyPictureCornerColors(self->layout, self->baseParts[costume]); \
    }

/* Called when a stage begins. The colors of the backgrounds are set only here: a costume that the player gets later keeps the color of
 * a locked one until the next stage. */
void CostumeIcons_construct(CostumeIcons *self)
{
    UiLayout *layout = newLayout();
    self->layout = layout;
    const PlayerStatus *status = &playerStatus;
    /* matching device: read the character as an enum. Its type differs from the zeros of the new layout then, which sets the order. */
    enum Character { BOY = PLAYER_BOY, GIRL = PLAYER_GIRL };
    if (*(const Character *)&playerStatus.character == BOY)
        loadLayout(layout, getLoader(), "cc_icon_b", ICON_LAYER);
    else
        loadLayout(layout, getLoader(), "cc_icon_g", ICON_LAYER);
    Layout_clearFlags(self->layout, SPRITE_SHOWN);
    Layout_visitPictures(self->layout);

    self->baseParts[0] = Layout_findPictureOrFirst(self->layout, costumeIcons_baseParts[0]);
    self->iconParts[0] = Layout_findPictureOrFirst(self->layout, costumeIcons_iconParts[0]);
    self->effectParts[0] = Layout_findPictureOrFirst(self->layout, costumeIcons_effectParts[0]);
    /* matching device: do-while; a for loop gives the same steps with other registers. */
    s32 i = 1;
    do {
        s32 *parts = partsOf(self, i);
        parts[ICON] = Layout_findPictureOrFirst(self->layout, costumeIcons_iconParts[i]);
        parts[QUESTION] = Layout_findPictureOrFirst(self->layout, costumeIcons_questionParts[i]);
        parts[BASE] = Layout_findPictureOrFirst(self->layout, costumeIcons_baseParts[i]);
        parts[EFFECT] = Layout_findPictureOrFirst(self->layout, costumeIcons_effectParts[i]);
        i++;
    } while (i < COSTUME_PLACES);

    self->baseTime = 0;
    f32 zero = self->baseTime;
    Layout_setPictureCornerColor(self->layout, self->baseParts[0], 0, 1, zero, zero, 1.0f);
    Layout_setPictureCornerColor(self->layout, self->baseParts[0], 1, 1, zero, zero, 0.7f);
    Layout_setPictureCornerColor(self->layout, self->baseParts[0], 2, 1, zero, zero, 0.7f);
    Layout_setPictureCornerColor(self->layout, self->baseParts[0], 3, 1, zero, zero, zero);
    Layout_applyPictureCornerColors(self->layout, self->baseParts[0]);
    COLOR_BASE(COSTUME_KNIGHT, 0.8984375f, 0.8984375f, 0.8984375f)
    COLOR_BASE(COSTUME_COWBOY, 0.0f, 0.6953125f, 0.9375f)
    COLOR_BASE(COSTUME_NINJA, 1.0f, 0.859375f, 0.09375f)
    COLOR_BASE(COSTUME_MAGICIAN, 0.953125f, 0.234375f, 0.9765625f)
    COLOR_BASE(COSTUME_MONK, 1.1328125f, 0.0f, 0.03125f)
    COLOR_BASE(COSTUME_HERO, 0.6875f, 0.4765625f, 0.6953125f)
    COLOR_BASE(COSTUME_MONKEY, 1.0f, 1.0f, 0.25f)
    self->end = self->layout->data->length - 1.0f;
    self->iconTime = 0.0f;
}

/* Called each time the menu opens. The background is animated from the start, the icons only from their second frame. The small
 * parts begin at a random angle from 0 to 3.13, so always in the same half of their circles. */
void CostumeIcons_reset(CostumeIcons *self)
{
    self->baseTime = 0;
    self->iconTime = 1.0f;
    for (s32 i = 0; i < COSTUME_PLACES; i++) {
        shifted(self)->iconScale[i] = 1.0f;
        shifted(self)->iconSpeed[i] = 0;
        self->isChosen[i] = false;
        shifted(self)->partScale[i] = 1.0f;
        shifted(self)->partSpeed[i] = 0;
        shifted(self)->angles[i][0] = Random_int(&gameRandom, 0, 314) * 0.01f;
        shifted(self)->angles[i][1] = Random_int(&gameRandom, 0, 314) * 0.01f;
    }
}

/*
 * One frame of the growing and shrinking of the icon at a place. When it is chosen or left, both speeds begin anew; then they
 * become smaller in each frame, so that the scale comes to rest near its target.
 */
void CostumeIcons_scaleIcon(CostumeIcons *self, s32 place, bool isChosen)
{
    s32 costume = costumeIcons_costumeAtPlace[place];
    if (self->isChosen[costume] != isChosen) {
        setIconSpeed(self, costume, 0.12f);
        setPartSpeed(self, costume, 0.32f);
    }
    self->isChosen[costume] = isChosen;
    f32 target = isChosen ? 1.4f : 1.0f;
    if (shifted(self)->iconScale[costume] > target)
        shifted(self)->iconScale[costume] -= shifted(self)->iconSpeed[costume];
    else if (shifted(self)->iconScale[costume] < target)
        shifted(self)->iconScale[costume] += shifted(self)->iconSpeed[costume];
    if (isChosen)
        shifted(self)->iconSpeed[costume] *= 0.74f;
    else
        shifted(self)->iconSpeed[costume] *= 0.64f;
    if (shifted(self)->partScale[costume] > target)
        shifted(self)->partScale[costume] -= shifted(self)->partSpeed[costume];
    else if (shifted(self)->partScale[costume] < target)
        shifted(self)->partScale[costume] += shifted(self)->partSpeed[costume];
    if (isChosen)
        shifted(self)->partSpeed[costume] *= 0.74f;
    else
        shifted(self)->partSpeed[costume] *= 0.56f;
}

/*
 * Draws the ring and moves its animations on by a frame. An owned costume shows its icon, its effect and its small parts, a locked
 * one only the question mark on its background.
 */
void CostumeIcons_draw(CostumeIcons *self, f32 opacity)
{
    s32 i;
    Layout_setFlags(self->layout, SPRITE_ONCE);
    Layout_setOpacity(self->layout, opacity, 0);
    Layout_setFrame(self->layout, self->iconTime);
    for (i = 0; i < COSTUME_PLACES; ++i) {
        Layout_setPictureFrame(self->layout, partsOf(self, i)[BASE], self->baseTime);
        Layout_setPictureFrame(self->layout, partsOf(self, i)[EFFECT], self->baseTime);
        if (i != COSTUME_NONE)
            Layout_setPictureFrame(self->layout, partsOf(self, i)[QUESTION], self->baseTime);
    }
    self->baseTime = self->end <= self->baseTime ? self->end : self->baseTime + 1.0f;

    for (i = 0; i < COSTUME_PLACES; ++i) {
        Layout_setPictureFrame(self->layout, partsOf(self, i)[ICON], self->iconTime);
        Layout_setPictureScaleFrame(self->layout, partsOf(self, i)[ICON], self->iconTime, shifted(self)->iconScale[i], shifted(self)->iconScale[i]);
        for (s32 n = 0; n < floatingPartCount(i); ++n) {
            s32 part = findFloatingPart(self, i, n + 1);
            f32 scale = shifted(self)->partScale[i];
            Layout_setPictureScaleFrame(self->layout, part, self->iconTime, scale, scale);
        }
        CostumeIcons_floatParts(self, i);
    }
    if (self->end <= self->iconTime)
        self->iconTime = self->end;
    else
        self->iconTime += 1.0f;

    for (s32 i = 1; i < COSTUME_PLACES; ++i) {
        /* matching device: begin at the status and count from there. */
        const PlayerStatus *status = (const PlayerStatus *)((const s32 *)&playerStatus + i - 1);
        if (status->items.costumes.state[1] == ITEM_OWNED) {    /* costumes[i] */
            Layout_clearPictureFlags(self->layout, partsOf(self, i)[QUESTION], SPRITE_SHOWN);
            Layout_setPictureFlags(self->layout, partsOf(self, i)[ICON], SPRITE_ALWAYS);
            Layout_setPictureFlags(self->layout, partsOf(self, i)[EFFECT], SPRITE_ALWAYS);
        } else {
            Layout_clearPictureFlags(self->layout, partsOf(self, i)[ICON], SPRITE_SHOWN);
            Layout_setPictureFlags(self->layout, partsOf(self, i)[QUESTION], SPRITE_ALWAYS);
            Layout_clearPictureFlags(self->layout, partsOf(self, i)[EFFECT], SPRITE_SHOWN);
            for (s32 n = 0; n < floatingPartCount(i); ++n)
                Layout_clearPictureFlags(self->layout, findFloatingPart(self, i, n + 1), SPRITE_ONCE);
        }
    }
}

/* ---- CostumeCursor --------------------------------------------------------------------------------------------------- */

typedef s32 Words __attribute__((vector_size(16)));

static inline bool isHeld(const PadState *pad, u32 button) { return pad->held & button; }

static inline Floats packVector(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the low float words in pairs. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Floats)__builtin_mips5900_ppacw(zw, xy);
}

static inline f32 vectorLength(Floats v)
{
    return __builtin_sqrtf(Vector_dot(v, v));
}

/* Moves halfway to the target until both agree to two decimals. */
/* matching device: retail expands both axes in place. */
static inline __attribute__((always_inline)) void approach(f32 &value, f32 target)
{
    if ((s32)(value * 100.0f) == (s32)(target * 100.0f))
        value = target;
    else if (value < target)
        value = value + (target - value) * 0.5f;
    else if (value > target)
        value = value - (value - target) * 0.5f;
}

/*
 * Reads the left stick (or the direction buttons, which count as a stick that is pushed all the way), moves the mark there and draws
 * it. Returns the place of the ring it points to, or PLACE_NOWHERE if the stick is not pushed all the way.
 */
s32 CostumeCursor_update(CostumeCursor *self)
{
    const PadState *pad = &pads_states;

    if (!D_00635548) {
        costumeCursor_stickX = pad->leftX;
        costumeCursor_stickY = pad->leftY;
        if (isHeld(pad, PAD_UP) && isHeld(pad, PAD_LEFT)) {
            costumeCursor_stickY = costumeCursor_stickX = -1.0f;
        } else if (isHeld(pad, PAD_UP) && isHeld(pad, PAD_RIGHT)) {
            costumeCursor_stickX = 1.0f;
            costumeCursor_stickY = -1.0f;
        } else if (isHeld(pad, PAD_DOWN) && isHeld(pad, PAD_LEFT)) {
            costumeCursor_stickX = -1.0f;
            costumeCursor_stickY = 1.0f;
        } else if (isHeld(pad, PAD_DOWN) && isHeld(pad, PAD_RIGHT)) {
            costumeCursor_stickY = costumeCursor_stickX = 1.0f;
        } else if (isHeld(pad, PAD_UP)) {
            costumeCursor_stickX = 0.0f;
            costumeCursor_stickY = -1.0f;
        } else if (isHeld(pad, PAD_DOWN)) {
            costumeCursor_stickX = 0.0f;
            costumeCursor_stickY = 1.0f;
        } else if (isHeld(pad, PAD_LEFT)) {
            costumeCursor_stickX = -1.0f;
            costumeCursor_stickY = 0.0f;
        } else if (isHeld(pad, PAD_RIGHT)) {
            costumeCursor_stickX = 1.0f;
            costumeCursor_stickY = 0.0f;
        }
    }

    Floats centre = packVector(0.0f, 0.0f, 0.0f, 0.0f);
    Floats stick = packVector(costumeCursor_stickX, costumeCursor_stickY, 0.0f, 0.0f);
    f32 length = vectorLength(__builtin_mips5900_vsub(15, centre, stick, stick));
    s32 place = PLACE_RETURN;
    f32 angle = 0.0f;
    /* From 0 at the bottom over the right (pi / 2) and the top (pi) to the left. */
    f32 direction = atan2f(-costumeCursor_stickX, -costumeCursor_stickY);
    f32 step = 0.785398185f;
    direction += 3.14159274f;
    for (s32 i = 0; i < PLACES; i++) {
        if (5.89048624f - step * i <= direction) {
            if (i == 0) {
                angle = 0.0f;
                place = PLACE_RETURN;
            } else {
                place = i;
                angle = step * (PLACES - i);
            }
            break;
        }
    }
    /* The same once more in steps of 22.5 degrees. Only half of it is ever used: the direction is at least pi here. */
    direction += 3.14159274f;
    if (direction <= 0.3925f)
        place = PLACE_KNIGHT;
    else if (direction <= 0.785f)
        place = PLACE_MONKEY;
    else if (direction <= 1.1775f)
        place = PLACE_MONKEY;
    else if (direction <= 1.57f)
        place = PLACE_HERO;
    else if (direction <= 1.9625f)
        place = PLACE_HERO;
    else if (direction <= 2.355f)
        place = PLACE_MONK;
    else if (direction <= 2.7475f)
        place = PLACE_MONK;
    else if (direction <= 3.14f)
        place = PLACE_RETURN;
    else if (direction <= 3.5325f)
        place = PLACE_RETURN;
    else if (direction <= 3.925f)
        place = PLACE_MAGICIAN;
    else if (direction <= 4.3175f)
        place = PLACE_MAGICIAN;
    else if (direction <= 4.71f)
        place = PLACE_NINJA;
    else if (direction <= 5.1025f)
        place = PLACE_NINJA;
    else if (direction <= 5.495f)
        place = PLACE_COWBOY;
    else if (direction <= 5.8875f)
        place = PLACE_COWBOY;
    else if (direction <= 6.28f)
        place = PLACE_KNIGHT;

    f32 x, y;
    if (length >= 1.0f) {
        f32 sine = fastSin(angle);
        f32 cosine = fastCos(angle);
        x = sine * 0.21f;
        y = cosine * 0.28f;
    } else {
        place = PLACE_NOWHERE;
        x = costumeCursor_stickX * 0.21f;
        y = costumeCursor_stickY * 0.28f;
    }
    approach(self->x, x);
    approach(self->y, y);
    Layout_setFlags(self->layout, SPRITE_ONCE);
    Layout_setOffset(self->layout, self->x, self->y);
    return place;
}

/* ---- CostumeMenuTask ------------------------------------------------------------------------------------------------- */

void CostumeMenuTask_delete(CostumeMenuTask *self)
{
    self->vtable = SceneProcess_vtable;
    _ZdlPv(self);
}

void CostumeMenuTask_destruct(CostumeMenuTask *self)
{
    self->vtable = SceneProcess_vtable;
}

void CostumeMenuTask_doNothing(CostumeMenuTask *)
{
}

/* Called in every frame of a stage. */
void CostumeMenuTask_run(CostumeMenuTask *)
{
    if (costumeMenu_isShown) {
        StepRunner_run(&costumeMenu_step);
        /* matching device: the last call is not a jump. */
        asm("");
    }
}

/* ---- CostumeIcons, continued ----------------------------------------------------------------------------------------- */

/*
 * Moves the small parts of a costume by one frame: each goes along a circle or a line around its place, every second one in the other
 * direction. Retail takes its distance and speed from iconScale[number of the part], so they follow the icons 0 and 1
 * and not the costume itself; probably a mistake.
 */
void CostumeIcons_floatParts(CostumeIcons *self, s32 costume)
{
    for (s32 i = 0; i < floatingPartCount(costume); ++i) {
        f32 x = sin(shifted(self)->angles[0][costume * 2 + i]) * (shifted(self)->iconScale[i] * 2.0f * 0.002f);
        f32 y = cos(shifted(self)->angles[0][costume * 2 + i]) * (shifted(self)->iconScale[i] * 2.0f * 0.002f);
        s32 part = findFloatingPart(self, costume, i + 1);
        x *= (playerStatus.character == PLAYER_BOY ? costumeIcons_floatWidthsBoy : costumeIcons_floatWidthsGirl)[i][costume];
        y *= (playerStatus.character == PLAYER_BOY ? costumeIcons_floatHeightsBoy : costumeIcons_floatHeightsGirl)[i][costume];
        Layout_setPictureOffset(self->layout, part, x, y);
        /* matching device: starting from the constant sets the operand order of the product. */
        f32 step = 0.08f;
        step *= shifted(self)->iconScale[i];
        if ((costume + i) % 2 == 0) {
            f32 &angle = angleOf(self, costume * 2 + i);
            angle = angle >= 3.14f ? angle - 6.28f : angle + step;
        } else {
            f32 &angle = angleOf(self, costume * 2 + i);
            angle = angle <= -3.14f ? angle + 6.28f : angle - step;
        }
    }
}
