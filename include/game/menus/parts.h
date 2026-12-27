#ifndef GAME_MENUS_PARTS_H
#define GAME_MENUS_PARTS_H

/*
 * What all menus are built from: tasks, choices, animated layouts, sprites and the pointer. The functions belong to other
 * original files (screen/layout, screen/sprite_layer, screen/pointer, screen/wipe, game/vibration); the comments say what
 * they do. All names are ours.
 *
 * A menu is usually a class below MenuTaskList with an UiAnimator (its pictures) and one or more MenuGrid (its choices).
 * Every frame MenuTaskList_update runs its tasks. A task is a method of the menu with a step number: it opens the menu,
 * waits for the player, closes it and deletes itself. When no task is left, the menu is finished.
 *
 * Places on the screen are parts of its width and height, from 0 to 1, unless something else is said.
 */

#include "game/types.h"

/* The state of one controller. pads_states has two of them. */
typedef struct PadState {
    u32 held;               /* PAD_... bits: down now */
    u32 pressed;            /* went down in this frame */
    f32 leftX, leftY;       /* the sticks, -1 to 1; y grows downwards */
    f32 rightX, rightY;
} PadState;

enum {
    PAD_SELECT = 0x1,
    PAD_START = 0x2,
    PAD_UP = 0x4,
    PAD_DOWN = 0x8,
    PAD_LEFT = 0x10,
    PAD_RIGHT = 0x20,
    PAD_TRIANGLE = 0x40,
    PAD_CROSS = 0x80,
    PAD_SQUARE = 0x100,
    PAD_CIRCLE = 0x200,
    PAD_L1 = 0x400,
    PAD_L2 = 0x800,
    PAD_L3 = 0x1000,
    PAD_R1 = 0x2000,
    PAD_R2 = 0x4000,
    PAD_R3 = 0x8000
};

/* What the player asks a menu for. MenuKeys_get returns one of these, PadInput_getMenuKey makes it from the buttons. */
enum MenuInput {
    MENU_NOTHING = 0,
    MENU_UP = 1,            /* also with the left stick, as the next three */
    MENU_DOWN = 2,
    MENU_LEFT = 3,
    MENU_RIGHT = 4,
    MENU_ACCEPT = 5,        /* CROSS or CIRCLE */
    MENU_CANCEL = 6,        /* TRIANGLE or SQUARE */
    MENU_PAGE_LEFT = 7,     /* L1 or L2 */
    MENU_PAGE_RIGHT = 8,    /* R1 or R2 */
    MENU_START = 9,
    MENU_SELECT = 10
};

/* The input of one controller for menus, with repetition while a button is held. menuKeys has two. */
typedef struct MenuPad {
    s32 input;              /* MenuInput */
    b8 isNew;             /* it was not held in the frame before */
    s32 last;
    s32 frames;             /* how long it is held */
} MenuPad;

/* ---- Tasks: methods that run once in each frame, with steps ---------------------------------------------------------- */

/* Special values of a step. */
#define TASK_PAUSED ((s32)0x80000001)   /* the method is not called */
#define TASK_DELETE ((s32)0x80000002)   /* the next update deletes the task */

typedef struct MenuTaskLink {
    struct MenuTaskLink *prev, *next;
    void *list;             /* the MenuTaskList it is in */
    void *task;
} MenuTaskLink;

/*
 * One task. It has eight levels, each with its own method and its own stack of eight steps, so that a method can call
 * another one and come back. Nearly all menus use only level 0. sizeof is 0x330.
 *
 *   Task_getStep(task)              the step it is at
 *   Task_setStep(task, step)        goes to a step
 *   Task_nextStep(task)              goes to the next step
 *   Task_pushStep(task, step, n)     calls a step: afterwards Task_popStep goes back; with n > 0 it goes back by
 *                                    itself after n frames
 *   Task_pushNextStep(task)              calls the next step
 *   Task_popStep(task)              goes back to the step that called this one
 *   Task_setLastStep(task, step)        the step with which the method is called once more when the task is deleted
 *   Task_setName(task, name)        gives it a name of up to 16 characters
 * Deleting it (delete task) ends it. If Task_setLastStep gave a step, its method is called a last time with it, otherwise not.
 * (Only if Task_setLastHandler chose a level without a step, the method is called with TASK_DELETE.)
 */
struct MenuTask;

/* The list of the tasks of an object, in 32 priorities; 0 comes first. The base class of the menus. The members of a
 * class below it begin at 0x238 (its sizeof is 0x240).
 *
 *   TaskList_update(list)              runs all tasks once, returns how many there are: 0 means that the menu is finished
 *   TaskList_add(list, task, n)     adds a task with priority n
 *   TaskList_find(list, name)        finds a task by its name
 *   TaskList_deleteAll(list)              deletes all tasks
 */
struct MenuTaskList;

#ifdef __cplusplus

struct MenuTask {
    /* 0x00: virtual functions */
    u8 pad04[0x10 - 0x04];
    u128 name;                      /* 0x10 */
    MenuTaskLink all;               /* 0x20: in the list of all tasks of the game */
    MenuTaskLink own;               /* 0x30: in the list of its owner */
    s32 level;                      /* 0x40: the present level */
    s32 depth[8];                   /* 0x44: for each level, the place of the present step in the next two tables */
    s32 step[8][8];                 /* 0x64 */
    s32 frames[8][8];               /* 0x164: goes back by itself after so many frames; 0 never */
    s32 methodKind[8];              /* 0x264: 0 a plain function, 2 a method, -1 none */
    struct Method {
        s32 delta;                  /* the two words of a pointer to a method, as GCC 3 makes them */
        void *function;
        void *object;
        s32 pad;
    } method[8];                    /* 0x284 */
    u8 pad304[0x324 - 0x304];
    s32 lastLevel;                  /* 0x324: level and step of the last call, when the task is deleted; or -1 */
    s32 lastStep;                   /* 0x328 */
    s32 pad32C;

    virtual ~MenuTask();
};

struct MenuTaskList {
    MenuTaskLink first[33];         /* 0x04: the start of each priority */
    s32 searchesOnePriority;        /* 0x214 */
    u8 pad218[0x220 - 0x218];
    u128 searchedName;              /* 0x220 */
    MenuTaskLink *found;            /* 0x230 */
    MenuTaskLink *running;          /* 0x234: the task that update calls next */

    virtual ~MenuTaskList();
};

#endif

/* ---- The pointer: an animated picture that glides to its place ------------------------------------------------------- */

/*
 *   MenuPointer_construct(p), MenuPointer_destruct(p)    constructor, destructor
 *   MenuPointer_load(p, layer, file, node)   loads its layout "ui_pointer" and shows it in a layer of sprites
 *   MenuPointer_unload(p)                      frees the layout
 *   MenuPointer_show(p, on)                  whether it is drawn
 *   MenuPointer_moveTo(p, x, y, speed)         where it goes to; speed is the part of the way for each frame, 0 jumps
 *   MenuPointer_fadeTo(p, opacity, speed)      the same for its opacity
 *   MenuPointer_update(p)                      moves it by one frame
 *   MenuPointer_draw(p)                      draws it
 */
typedef struct Pointer {
    struct UiLayout *layout;
    b8 isShown;                   /* 0x04 */
    f32 time, end;                  /* 0x08: of its animation, in frames */
    f32 speed;                      /* 0x10 */
    u8 pad14[0x20 - 0x14];
    u128 position, target;          /* 0x20 */
    f32 opacity, targetOpacity, opacitySpeed; /* 0x40 */
    u8 pad4C[0x60 - 0x4C];
} Pointer;

/* ---- Choices --------------------------------------------------------------------------------------------------------- */

typedef struct GridCell {
    s32 column, row;
} GridCell;

/* What a cell of a grid is, besides 0 for one that can be chosen. CursorGrid_setSize closes each row and the last row. */
enum {
    GRID_WALL = -1,                 /* the cursor stays where it is */
    GRID_WRAP = -2,                 /* it goes on at the other side */
    GRID_SKIP = -3                  /* it goes on to the next cell */
};

/*
 * A table of choices with a pointer. sizeof is 0xC0.
 *
 *   TextMenu_construct(g), TextMenu_destruct(g)            constructor, destructor
 *   TextMenu_setSize(g, columns, rows, wrapX, wrapY) makes the cells; frees the old ones
 *   CursorGrid_setCell(g, column, row, value)          sets a cell: 0 or GRID_...; CursorGrid_getCell reads it
 *   TextMenu_setText(g, column, row, place, size, file, key, style)  the text of a cell and its place, from the origin
 *   TextMenu_createPointer(g, layer, offset, speed)        loads the pointer; offset is from the cell to the pointer
 *   CursorGrid_getPlace(g)                              the chosen cell (GridCell *)
 *   TextMenu_setPlace(g, column, row)                 chooses a cell; TextMenu_setPlaceTo takes a GridCell
 *   TextMenu_update(g, port, repeat, pageButtons)   every frame: moves the choice with the controller and draws the
 *                                                 pointer; returns whether the choice moved. With pageButtons L1, L2
 *                                                 and R1, R2 also move it to the left and to the right
 *   TextMenu_clear(g)                              frees the texts and the pointer
 */
typedef struct MenuGrid {
    const void *vtable;
    s8 *cells;                      /* 0x04 */
    u32 mirrorColumns : 1;          /* 0x08: left and right change places */
    u32 mirrorRows : 1;
    GridCell chosen;                /* 0x0C */
    s32 columns, rows;              /* 0x14 */
    s32 pad1C;
    u128 origin;                    /* 0x20 */
    Pointer pointer;                /* 0x30 */
    f32 pointerSpeed;               /* 0x90 */
    s32 pad94[3];
    u128 pointerOffset;             /* 0xA0 */
    s32 *texts;                     /* 0xB0: the handle of a text for each cell */
    u128 *places;                   /* 0xB4 */
    s32 padB8[2];
} MenuGrid;

/* ---- Steps of a screen ----------------------------------------------------------------------------------------------- */

/*
 * What a screen does at present: a function that is called in every frame, until it gives another one to StepRunner_change. It
 * is simpler than a MenuTask and stands in a variable.
 *
 *   StepRunner_start(s, function), StepRunner_change(s, function)  goes to a step
 *   StepRunner_run(s)                                        every frame: runs it
 *   StepRunner_stop(s)                                        stops
 * Two functions for its values, which do not use the step: StepRunner_increase(s, value, speed, end) adds speed, but not beyond the
 * end, and StepRunner_decrease(s, value, speed, end) takes it away.
 */
typedef struct UiStep {
#ifdef __cplusplus
    void (*run)();
#else
    void (*run)(void);
#endif
    b8 isStarted;                   /* 0x04: the function sets it in its first call */
    b8 isRunning;                   /* 0x05 */
} UiStep;

/* ---- Pictures -------------------------------------------------------------------------------------------------------- */

/* Bits of UiSprite::flags. */
enum {
    SPRITE_ALWAYS = 4,              /* drawn in every frame */
    SPRITE_ONCE = 8,                /* drawn in this frame */
    SPRITE_SHOWN = SPRITE_ALWAYS | SPRITE_ONCE
};

/* A flat picture over the scene. spriteLayers_newSprite(layer) takes one for one frame, Sprite_setTexture gives it a texture,
 * Sprite_setPriority(sprite, priority, 1) puts it in front of or behind the others. include/game/screen/sprite_layer.h has the layers. */
typedef struct UiSprite {
    void *vtable;
    u32 flags;                      /* 0x04: 1 visible, 2 taken out of the layer after this frame */
    f32 x, y;                       /* 0x08 */
    f32 left, top;                  /* 0x10: the first corner */
    f32 corner1X, corner1Y;         /* 0x18: the other three corners, from the first one */
    f32 corner2X, corner2Y;
    f32 corner3X, corner3Y;
    f32 anchorX, anchorY;           /* 0x30: the point of the picture that stands at its place, 0.5 is its middle */
    f32 scaleX, scaleY, scaleZ;     /* 0x38: around the center */
    f32 scaleCenterX, scaleCenterY; /* 0x44: parts of the picture, 0.5 is its middle */
    f32 angleX, angleY, angleZ;     /* 0x4C: radians */
    f32 turnCenterX, turnCenterY;   /* 0x58 */
    u16 width, height;              /* 0x60: pixels */
    f32 u0, v0, u1, v1;             /* 0x64: the part of the texture */
    u32 colors[4];                  /* 0x74: of the corners, ABGR; 0x80 is 1.0 */
    u8 blend;                       /* 0x84: way of blending with what is behind, 0 to 5 */
    u8 mode;                        /* 0x85: chooses the type of the quad (SpriteLayer_draw): 4, 5 or 6 here */
    u8 pad86[0x94 - 0x86];
    s32 layer;                      /* 0x94 */
    u8 pad98[0xA0 - 0x98];
    u16 textureWidth, textureHeight; /* 0xA0: pixels; u and v are multiplied by them. Sprite_setTexture sets them */
} UiSprite;

/* Which part of the texture a part of a layout shows, at a time of its animation. */
typedef struct UiPictureKey {
    f32 time;
    f32 u0, v0, u1, v1;
} UiPictureKey;

/* A part of a layout as it is in the file: the start of its animations. Layout_getPicture(l, part) gives its address. */
typedef struct UiPartData {
    char name[0x20];
    char texture[0x40];
    f32 left, top, right, bottom;   /* 0x60: from its place */
    f32 x, y;                       /* 0x70: its place */
    f32 scaleX, scaleY;             /* 0x78 */
    u8 pad80[4];
    f32 opacity;                    /* 0x84 */
    f32 u0, v0, u1, v1;             /* 0x88: the part of the texture */
    void *placeKeys, *opacityKeys;  /* 0x98 */
    UiPictureKey *pictureKeys;      /* 0xA0 */
    void *scaleKeys;                /* 0xA4 */
    void *packedPlaceKeys;          /* 0xA8: instead of placeKeys, in whole numbers */
    u8 padAC[0xB8 - 0xAC];
} UiPartData;

/*
 * A group of pictures that were laid out with an editor and can be animated ("ui_title_menu"). Its parts have names and
 * numbers. The functions are in screen/wipe; "part" is the number of a part, those without it act on all parts:
 *
 *   LayoutFinder_find(loader, name, file, node)  finds the data of a layout
 *   Layout_setFile(l, data)           constructor: takes the data; Layout_clear frees the pictures
 *   Layout_createSprites(l, layer)          makes its sprites in a layer
 *   Layout_findPictureOrFirst(l, name)           the number of a part (0 if there is none); Layout_findPicture returns -1 then
 *   Layout_getSprite(l, part)           its UiSprite
 *   Layout_setFlags, _0038DA38         sets flags of the sprites: 8 draws them in this frame, 4 always
 *   Layout_clearFlags, _0038DAC8         clears flags
 *   Layout_setOpacity, _0038DC78         opacity: (l, opacity, 0), (l, part, 0, opacity)
 *   Layout_setColor, _0038DEB0         color: (l, r, g, b)
 *   Layout_setPictureBrightness(l, part, light)    color and opacity of a part at once; above 1.0 it is blended in another way
 *   Layout_setPriority, _0038E3D0         priority
 *   Layout_setTextureMode, _0038E160         UiSprite::mode
 *   Layout_setPictureBlend                    way of blending of a part, UiSprite::blend
 *   Layout_setOffset, _0038EC34         moves it by x and y
 *   Layout_setPictureScale, Layout_setPictureRotation     scale and angle of a part
 *   Layout_getPicturePoint(l, part, corner)   the place of a corner; 4 is the middle
 *   Layout_setFrame(l, time)           sets all animations to a time in frames. One by one: _0038F10C place and rotation,
 *                                    _0038F560 piece of the texture (digits), _0038F858 scale, _0038F3CC opacity
 */
typedef struct UiLayout {
    struct UiLayoutData {
        u32 magic;
        u8 parts;                   /* how many parts */
        u8 tracks;
        s16 pad6;
        f32 length;                 /* 0x08: frames */
    } *data;
    void **partData;
    struct UiPart {
        UiSprite *sprite;
        u8 r, g, b, a;
        u32 colors[3];
        b8 hasOneColor;
    } *parts;
    s32 pad0C[4];
} UiLayout;

enum { UI_SLOTS = 32 };

/* What the animation of a slot does. */
enum UiMode {
    UI_REWIND_LOOP = -2,
    UI_REWIND = -1,                 /* back to time 0, then UI_HOLD */
    UI_HOLD = 0,
    UI_ONCE = 1,                    /* to the end, then UI_HOLD */
    UI_LOOP = 2,
    UI_OFF = 3,                     /* neither moved nor drawn */
    UI_REMOVE = 4
};

/* The slots of an animator, by number: 32 layouts or parts of layouts, each with its own time. */
typedef struct UiSlots {
    UiLayout *layout[UI_SLOTS];     /* 0x000 */
    s32 mode[UI_SLOTS];             /* 0x080: UiMode */
    s32 tracks[UI_SLOTS];           /* 0x100: 1 place, 2 picture, 4 scale, 8 opacity, 0x10 runs while paused */
    s32 part[UI_SLOTS];             /* 0x180: the part of the layout, or -1 for all of it */
    f32 step[UI_SLOTS];             /* 0x200: frames of the animation for each frame of the game */
    f32 time[UI_SLOTS];             /* 0x280 */
    f32 start[UI_SLOTS];            /* 0x300 */
    f32 end[UI_SLOTS];              /* 0x380 */
    f32 x[UI_SLOTS], y[UI_SLOTS];   /* 0x400: moves it on the screen */
} UiSlots;

/*
 * The pictures of a menu. sizeof is 0x508.
 *
 *   GameLayoutSet_construct(a), GameLayoutSet_destruct(a)               constructor, destructor
 *   GameLayoutSet_load(a, slot, layer, file, node, name)  loads a layout into a slot
 *   GameLayoutSet_takePicture(a, slot, from, part)               the slot gets one part of the layout in slot "from"
 *   GameLayoutSet_getSprite(a, slot, part)                     the UiSprite of a part (by name; 0 is the first)
 *   GameLayoutSet_setOpacity(opacity, a, slot, part)            opacity, 0 to 1
 *   GameLayoutSet_setColor(a, slot, part, r, g, b)            color
 *   GameLayoutSet_update(a)                                 every frame: moves and draws all slots
 *   GameLayoutSet_remove(a, slot), GameLayoutSet_clear(a)         frees one slot, all slots
 */
typedef struct UiAnimator {
    const void *vtable;
    UiSlots slots;                  /* 0x004 */
    s32 paused;                     /* 0x504 */
} UiAnimator;

/*
 * Other functions that nearly every menu uses:
 *
 *   MenuKeys_get(MenuPad *, repeat)     the MenuInput of this frame; repeat: 0 none; the others begin after
 *                                        20 frames: 1 every 16 frames, 2 every 8, 3 every 4, 4 as 3 but every 2 after
 *                                        60 frames
 *   sound_play(name)                  plays a sound of the menu by its name
 *   spriteLayers_create(layer, textures, sprites), spriteLayers_delete(layer)  makes and frees a layer of sprites
 *   spriteLayers_addTexture(layer, texture), spriteLayers_findTexture(layer, texture)   loads a texture for a layer, its number there
 *   screenFade_toBlack(seconds)               the picture fades to black; 0 at once
 *   screenFade_fromBlack(seconds)               it comes back; screenFade_toWhite and screenFade_fromWhite do the same with white
 *   screenFade_isBusy()                      a fade is running
 *   text_create(file, key, style)      makes the text with that key; returns a handle, 0 without a text
 *   SHandle_isAlive(handle), SHandle_h2p(handle)  is the object still there, its address (texts: TextLabel, text_panel.h)
 *   CTask_kill(text)                  removes a text
 *   TextLabel_setScreenPlace(text, place), TextLabel_setScale(text, size), TextLabel_setStays(text, on), TextLabel_setCentred(text, on)
 *                                        place, scale of the letters, stays until it is removed, centred
 *   Random_int(gameRandom, low, high) a random number, low <= n < high; Random_nextFloat(gameRandom) from 0 to 1
 *   secondsToFrames(seconds)               seconds in frames
 *
 * Named values: tables from a name of 32 characters to a number or another name. getGameValues() is the table that is
 * saved on the memory card, getGlobalValues() the one that lasts until the console is switched off (probably).
 *   Variables_getNumber(table, name)           a number, 0 if there is none
 *   Variables_setNumber(table, name, number)   sets it
 *   Variables_getText(result, table, name)   a name; Variables_setText(table, name, name) sets it
 *
 * Numbers: game_pictureRate frames for each second (59.94, or 50 on PAL), game_pictureTime seconds for each frame, pictureHeight height of the
 * screen in pixels (448, or 512 on PAL); its width is 512. playerStatus is the state of the player (lives, gadgets).
 */

#endif
