#ifndef GAME_MENUS_GALLERY_H
#define GAME_MENUS_GALLERY_H

/*
 * The gallery of the station: the things that the player has bought or found (books, cards, music, films, minigames,
 * songs of the genie, looks of the car) and the menu of the training. C++ only.
 *
 * Three layers, one inside the other:
 *
 *   GalleryMenu     chooses one of the objects in a room, for example a shelf. LEFT and RIGHT go from object to object, a
 *                   camera flies along. There is one class for each room.
 *   GalleryPanel    what opens on an object: a window with a field for each thing of this kind (PuzzlePanel), a question
 *                   (QuestionPanel), the wheel of songs (SongPanel) or of cars (CarPanel).
 *   GalleryViewer   shows one of these things: a text (TextViewer), a picture (PictureViewer), a hint with pages
 *                   (HintViewer), or plays music (MusicViewer).
 *
 * The upper layer calls update of the lower one in each frame, and deletes it when its isClosed is true.
 *
 * Two owners make the menus. In the station a ScreenLauncherEntity opens a GalleryLauncher, which makes the menu of a room.
 * When the player takes an object there, the scene of the game changes: gallery_createScene makes an EntryScene, whose
 * EntryMenu shows the panel of this one object, or a BookScene for the book of the caught monkeys. Afterwards the game goes
 * back to the station.
 *
 * The things are numbered through, see GalleryItem. PlayerStatus::collected says which of them the player has.
 */

#include "game/menus/gadget_select.h"
#include "game/menus/memory_card.h"     /* GameScene */
#include "game/menus/modal_screen.h"
#include "game/menus/player_status.h"
#include "game/menus/query_window.h"

/* ---- What there is to see -------------------------------------------------------------------------------------------- */

/* What an object of the gallery contains. */
enum GalleryKind {
    GALLERY_TEXTS = 0,
    GALLERY_PICTURES = 1,
    GALLERY_HINTS = 2,
    GALLERY_MUSIC = 3,
    GALLERY_SONGS = 4,              /* minidiscs for the genie: which song he dances to */
    GALLERY_CARS = 5,               /* the look of the remote-controlled car */
    GALLERY_GAMES = 6,              /* a minigame; it starts after a question, without an EntryScene */
    GALLERY_MOVIES = 7,
    GALLERY_BOOK = 8                /* the book of the caught monkeys */
};

/* The first number of each group of things, for PlayerStatus::collected. The names are those of the objects ("gallery_zako"). */
enum GalleryItem {
    ITEM_ENEMY_CARDS = 0,           /* 30 pictures */
    ITEM_FILE4 = 30,                /* 30 pictures, "setup" */
    ITEM_FILE2 = 60,                /* 20 pictures, "doubt" */
    ITEM_FILE1 = 80,                /* 30 pictures, "secret" */
    ITEM_HINTS = 110,               /* 20 */
    ITEM_CARS = 130,                /* 3; the first of the four cars is always there */
    ITEM_GAMES = 133,               /* 3, see CollectedItem in player_status.h */
    ITEM_FILE3 = 136,               /* 20 texts, "data" */
    ITEM_DIARY = 156,               /* 20 texts */
    ITEM_MUSIC = 176,               /* 50 */
    ITEM_SONGS = 226,               /* 3; the first of the four songs is always there */
    ITEM_MOVIES = 229               /* 30 */
};

/* An object in a room. */
struct GalleryEntry {
    const char *object;             /* 0x00: its name in the stage */
    const char *textPrefix;         /* 0x04: its texts in "itemtext" are PREFIX_1, PREFIX_1_text, ... */
    s32 count;                      /* 0x08: how many things it contains */
    s32 kind;                       /* 0x0C: GalleryKind */
    const char *puzzle;             /* 0x10: the layout with a picture for each thing, for a PuzzlePanel */
    s32 firstItem;                  /* 0x14: GalleryItem */
};

struct GalleryMovie {
    enum { FILM = 0, REAL_TIME = 1 };

    s32 kind;                       /* a film from the disc, or a scene that the game plays itself */
    const char *name;               /* of a scene: with '_' at its end there is one for the boy and one for the girl */
};

/* A training. */
struct TutorialEntry {
    const char *name;               /* "tuto_g_ami" */
    const char *stage;              /* "tg_ami": with this name the training is started */
    u16 isCostume;                  /* 0: it is about a gadget */
    u16 number;                     /* of the gadget or costume: the player must have it */
    const char *part;               /* 0x0C: its picture in the layout; it ends with '0' for a costume */
};

/* A song or a car, with the place of its model on the wheel. */
struct SongEntry {
    const char *model;
    f32 x, z;
    const char *sound;              /* what is played while it is in front */
    const char *motion;             /* and how the genie dances */
};

struct CarEntry {
    const char *model;              /* for the boy; the name for the girl has a 'g' as its fourth letter */
    f32 x, z;
};

/* ---- GalleryViewer: shows one thing ---------------------------------------------------------------------------------- */

struct GalleryMenu;

struct GalleryViewer {
    bool isClosed;                  /* 0x04 */
    GalleryMenu *menu;              /* 0x08 */
    s32 firstItem, count;           /* 0x0C */
    s32 index;                      /* 0x14: the thing that is shown, from 0 */
    char textPrefix[0x60 - 0x18];   /* 0x18: of the names of its texts */
    /* sounds */
    simd::Octaword closeSound;      /* 0x60 */
    simd::Octaword zoomInSound;     /* 0x80 */
    simd::Octaword zoomOutSound;    /* 0xA0 */
    simd::Octaword turnSound;       /* 0xC0: the next one */
    /* kinds of letters */
    simd::Octaword titleStyle;      /* 0xE0 */
    simd::Octaword longTextStyle;   /* 0x100 */
    simd::Octaword shortTextStyle;  /* 0x120 */

    virtual ~GalleryViewer();
    virtual void update() = 0;      /* 0x08 */
};

/* sizeof is 0x140. */

/* A title and a text, for the files of data and the diary. */
struct TextViewer : GalleryViewer {
    s32 title, text;                /* 0x140: handles of the two texts on the screen */

    virtual ~TextViewer();
    virtual void update();
};

/*
 * The pictures of PictureViewer and HintViewer are the pages of one file, /etc/shop/itemdata.bin. A page is asked for, and
 * some frames later it is in memory. Then it takes the place of a texture of the layout.
 */
struct PictureViewer : GalleryViewer {
    s32 title, text;                /* 0x140 */
    s32 file;                       /* 0x148: the number of the opened file */
    s32 wantedPicture;              /* 0x14C: it is being loaded; -1 none */
    s32 shownPicture;               /* 0x150: -1 none */
    s32 firstPage;                  /* 0x154: in the file */
    s32 pictures;                   /* 0x158 */
    bool isReady;                   /* 0x15C: the picture is shown */
    bool isClosing;                 /* 0x15D */
    bool isZoomed;                  /* 0x15E: SELECT makes it twice as large and hides everything else */
    Tween zoom;                     /* 0x160: size of the picture */
    Tween lowered;                  /* 0x178: how far it moves down for that, in parts of the screen */

    virtual ~PictureViewer();
    virtual void update();
};

/* sizeof is 0x190. */

/* A hint: a dark picture with a text of one to three pages before it. */
struct HintViewer : GalleryViewer {
    enum { PICTURES_PER_HINT = 4 };

    s32 title, text;                /* 0x140 */
    s32 file;                       /* 0x148 */
    s32 wantedPicture, shownPicture; /* 0x14C: as in PictureViewer */
    bool isReady;                   /* 0x154 */
    bool isPictureOnly;             /* 0x155: SELECT takes the text away and makes the picture bright */
    s32 firstPage;                  /* 0x158 */
    s32 pictures;                   /* 0x15C: how many things the object contains */
    s32 page;                       /* 0x160: of the text, from 0 */
    s32 pages;                      /* 0x164 */
    Tween light;                    /* 0x168: of the picture, 0.4 behind the text, otherwise 1 */

    virtual ~HintViewer();
    virtual void update();
};

/* Plays one piece of music, while the music of the station is silent. */
struct MusicViewer : GalleryViewer {
    enum Source {
        STREAM = 0,                 /* the name in the table ends with ".x" */
        STAGE_MUSIC = 1
    };

    enum Step {
        FADE_OUT,
        WAIT,
        PLAYING,                    /* until TRIANGLE or SQUARE */
        STOPPING,
        DONE
    };

    s32 unknown_140;                /* the handle of a text; always 0 */
    s32 source;                     /* 0x144 */
    s32 step;                       /* 0x148 */
    f32 waitTime;                   /* 0x14C: seconds */
    s32 stageMusic;                 /* 0x150: its handle */
    s32 stream;                     /* 0x154: its number, -1 none */
    s32 request;                    /* 0x158: the music of the station, which is loaded again */
    simd::Octaword name;            /* 0x160: without the ".x" */

    virtual ~MusicViewer();
    virtual void update();
};

/* sizeof is 0x180. */

/* ---- GalleryPanel: what opens on an object --------------------------------------------------------------------------- */

struct GalleryPanel {
    s32 count;                      /* 0x04: how many things there are */
    s32 index;                      /* 0x08: where the player is */
    s32 chosen;                     /* 0x0C: -1 until a car was taken */
    bool isClosed;                  /* 0x10 */
    s32 kind;                       /* 0x14: GalleryKind; 9 for a question */
    s32 firstItem;                  /* 0x18 */
    char textPrefix[0x40];          /* 0x1C */
    GalleryViewer *viewer;          /* 0x5C: null while the player chooses */
    GalleryMenu *menu;              /* 0x60 */
    simd::Octaword nextScene;       /* 0x70: the film to play when all is closed; or empty */
    /* sounds */
    simd::Octaword moveSound;       /* 0x90 */
    simd::Octaword cancelSound;     /* 0xB0 */
    simd::Octaword acceptSound;     /* 0xD0 */
    simd::Octaword refuseSound;     /* 0xF0: for a thing that the player does not have */
    simd::Octaword titleStyle;      /* 0x110: the kind of letters */

    virtual ~GalleryPanel();
    virtual void update() = 0;      /* 0x08 */
};

/* sizeof is 0x130. */

/* A window with up to 50 fields. The things that the player has are the pieces of one large picture. */
struct PuzzlePanel : GalleryPanel {
    enum { MAX_PIECES = 50, COLUMNS = 10 };

    s32 title;                      /* 0x130: handle of the text with the name of the thing */
    s32 titleIndex;                 /* 0x134: the thing it is for */
    const char *puzzle;             /* 0x138: name of the layout with the parts "p01" to "p50" */
    bool isClosing;                 /* 0x13C: the picture fades out */
    Tween light;                    /* 0x140: of the pieces: 1, or 0.4 behind a viewer */
    u128 titlePlace;                /* 0x160: pixels */
    s32 refuseWait;                 /* 0x170: frames until the sound for a missing thing may come again */

    virtual ~PuzzlePanel();
    virtual void update();
};

/* sizeof is 0x180. */

/* "Do you want to ...?" After a yes it does it. */
struct QuestionPanel : GalleryPanel {
    enum Question { MINIGAME = 0, TUTORIAL = 1, SONG = 2, CAR = 3 };

    s32 unknown_130;
    s32 question;                   /* 0x134 */
    s32 number;                     /* 0x138: which game, training, song or car */
    s32 answer;                     /* 0x13C: YesNoAnswer */
    YesNoWindow *window;            /* 0x140 */

    virtual ~QuestionPanel();
    virtual void update();
};

/* sizeof is 0x150. */

struct StageModel;

/* Four minidiscs on a wheel, and the genie who dances to the one in front. */
struct SongPanel : GalleryPanel {
    enum { SONGS = 4 };

    s32 title;                      /* 0x130 */
    StageModel *models[SONGS];      /* 0x134 */
    StageModel *genie;              /* 0x144 */
    s32 degrees;                    /* 0x148: how far the wheel is turned; song n is in front at n * 90 */
    s32 turnsLeft;                  /* 0x14C: the last button was LEFT */
    s32 playedSong;                 /* 0x150: -1 none */
    f32 background;                 /* 0x154: how far the picture behind has moved, 0 to 1 */
    f32 bobAngle;                   /* 0x158: radians: the disc in front goes up and down */
    s32 unknown_15C;                /* 0 */
    bool isOwned[SONGS];            /* 0x160 */
    QuestionPanel *question;        /* 0x164: null if there is none */
    bool isClosing;                 /* 0x168 */
    s32 stream;                     /* 0x16C: the number of the music that is played, -1 none */

    virtual ~SongPanel();
    virtual void update();
};

/* sizeof is 0x170. */

/* Four cars on a wheel. */
struct CarPanel : GalleryPanel {
    enum { CARS = 4 };

    s32 title, text;                /* 0x130 */
    StageModel *models[CARS];       /* 0x138 */
    s32 degrees, turnsLeft;         /* 0x148: as in SongPanel */
    f32 background;                 /* 0x150 */
    f32 angles[CARS];               /* 0x154: radians: the car in front turns around itself */
    s32 whiteTime;                  /* 0x164: frames until the picture comes back after a car was taken */
    bool unknown_168;               /* false */
    bool isOwned[CARS];             /* 0x169 */
    bool isClosing;                 /* 0x16D */
    QuestionPanel *question;        /* 0x170 */

    virtual ~CarPanel();
    virtual void update();
};

/* sizeof is 0x180. */

/* ---- GalleryMenu: chooses an object in a room ------------------------------------------------------------------------ */

struct GalleryMenu {
    enum { MAX_ENTRIES = 16, LAYER = 24 };

    /* The files with the layouts, all in /etc/shop. */
    enum LayoutFile { UI_GALLERY = 0, UI_STATION_GALLERY = 1, UI_CHANGE_CAR = 2, UI_CHANGE_MAJIN = 3 };

    const GalleryEntry *entries;    /* 0x04: null in the menu of the training */
    s32 count;                      /* 0x08 */
    char layoutPath[0x80];          /* 0x0C */
    LayoutFile layoutFile;          /* 0x8C */
    simd::Octaword oldCamera;       /* 0x90: the camera before the menu was opened */
    s32 index;                      /* 0xB0: the chosen object */
    s32 shownIndex;                 /* 0xB4: the one the camera shows; -1 at first */
    u128 itemMatrix[4];             /* 0xC0: of the chosen object; the pointer goes to its position */
    bool isAvailable[MAX_ENTRIES];  /* 0x100: the others are skipped */
    bool isClosed;                  /* 0x110 */
    bool isCancelled;               /* 0x111 */
    bool isAccepted;                /* 0x112: the player has taken an object */
    LayoutSet *layouts;             /* 0x114 */
    s32 title;                      /* 0x118: handle of the text with the name of the object */
    u128 titlePlace;                /* 0x120: pixels */
    u128 titleScale;                /* 0x130 */
    s32 firstTitle;                 /* 0x140: the place of the first name in gallery_titles */
    GalleryPanel *panel;            /* 0x144: what is open on the object, or null */
    /* sounds */
    simd::Octaword moveSound;       /* 0x150 */
    simd::Octaword cancelSound;     /* 0x170 */
    simd::Octaword acceptSound;     /* 0x190: not used here */

    virtual void choose();                              /* 0x00: updates the panel, or reads the controller */
    virtual void open() = 0;                            /* 0x04: loads the files, makes the cameras */
    virtual void close() = 0;                           /* 0x08 */
    virtual void update() = 0;                          /* 0x0C: every frame */
    virtual void addCameras();                          /* 0x10: one for each object */
    virtual void removeCameras();                       /* 0x14 */
    virtual const GalleryEntry *getEntry();             /* 0x18: the chosen one */
    virtual const simd::Octaword *getMusicName(s32 index); /* 0x1C: of a piece of music, or null */
    virtual ~GalleryMenu();                             /* 0x20 */
};

/* sizeof is 0x1B0. */

struct TutorialMessage;             /* a message that is shown once, when the player comes to a menu for the first time */

struct MessageHolder {
    TutorialMessage *message;       /* null when it is over */
};

/* The room with the films, the music and the songs. */
struct TheaterMenu : GalleryMenu {
    const simd::Octaword *musicNames; /* 0x1B0: not set here */
    MessageHolder message;          /* 0x1B4 */
    bool isReady;                   /* 0x1B8: the message is over and the layouts are shown */
    s32 available;                  /* 0x1BC: objects with something in them; without any the menu closes at once */

    virtual void open();
    virtual void close();
    virtual void update();
    virtual void addCameras();
    virtual const GalleryEntry *getEntry();
    virtual const simd::Octaword *getMusicName(s32 index);
    virtual ~TheaterMenu();
};

/* The room with the three minigames. */
struct GameMenu : GalleryMenu {
    const simd::Octaword *musicNames;
    MessageHolder message;
    bool isReady;
    s32 available;

    virtual void open();
    virtual void close();
    virtual void update();
    virtual void addCameras();
    virtual const GalleryEntry *getEntry();
    virtual const simd::Octaword *getMusicName(s32 index);
    virtual ~GameMenu();
};

/* The room with books, files, cards and cars. The first object, the book of the monkeys, is always available. */
struct ExhibitMenu : GalleryMenu {
    MessageHolder message;          /* 0x1B0 */
    bool isReady;                   /* 0x1B4 */
    s32 available;                  /* 0x1B8 */

    virtual void open();
    virtual void close();
    virtual void update();
    virtual void addCameras();
    virtual const GalleryEntry *getEntry();
    virtual const simd::Octaword *getMusicName(s32 index);
    virtual ~ExhibitMenu();
};

/* sizeof of these three is 0x1C0. */

/*
 * The trainings: a wheel with the gadgets and, if the player has one, a second wheel with the costumes. UP and DOWN change
 * between them. A training can only be chosen if the player has the gadget or costume.
 */
struct TutorialMenu : GalleryMenu {
    enum { GADGETS_END = 8, ENTRIES = 15 };     /* 0 to 7 are gadgets, 8 to 14 costumes */

    /* The frame of a wheel at which entry n is in front: FIRST_FRAME + n * FRAMES. */
    enum { FIRST_FRAME = 25, FRAMES = 10, GADGET_CIRCLE = 80, COSTUME_CIRCLE = 70 };

    MessageHolder message;          /* 0x1B0 */
    bool isReady;                   /* 0x1B4 */
    /* names of the layouts */
    simd::Octaword gadgetBase;      /* 0x1C0: ui_training_menu */
    simd::Octaword arrow;           /* 0x1E0: ui_training_arrow */
    simd::Octaword arrow2;          /* 0x200: ui_training_arrow2 */
    simd::Octaword help;            /* 0x220: ui_training_help */
    simd::Octaword nameWindow;      /* 0x240: ui_training_name */
    simd::Octaword costumeWheel;    /* 0x260: ui_training_change_b, or _g for the girl */
    simd::Octaword gadgetWheel;     /* 0x280: ui_training_mecha */
    simd::Octaword costumeBase;     /* 0x2A0: ui_training_menu_change */
    simd::Octaword gadgetName;      /* 0x2C0: ui_training_mechaname, one frame for each */
    simd::Octaword costumeName;     /* 0x2E0: ui_training_changename */
    bool isGadgetRow;               /* 0x300: which of the two wheels is chosen */
    s32 gadget;                     /* 0x304: the entry in front, 0 to 7 */
    s32 costume;                    /* 0x308: 8 to 14 */
    s32 gadgetFrame, gadgetStep;    /* 0x30C: where the wheel is, and 1 or -1 */
    s32 costumeFrame, costumeStep;  /* 0x314 */
    bool hasCostumes;               /* 0x31C */

    virtual void choose();
    virtual void open();
    virtual void close();
    virtual void update();
    virtual void addCameras();
    virtual void removeCameras();
    virtual ~TutorialMenu();
};

/* sizeof is 0x320. */

/* Shows the panel of one object, without a room. */
struct EntryMenu : GalleryMenu {
    simd::Octaword object;          /* 0x1B0: the name of the object */
    simd::Octaword nextScene;       /* 0x1D0: from the panel: the film to play, or empty */
    const simd::Octaword *musicNames; /* 0x1F0: /etc/shop/itemtbl.bin */
    s32 kind;                       /* 0x1F4: GalleryKind */
    s32 frames;                     /* 0x1F8: since it was opened; the panel comes after 10 */
    s32 chosen;                     /* 0x1FC: from the panel: -1, or a car was taken */

    virtual void open();
    virtual void close();
    virtual void update();
    virtual const simd::Octaword *getMusicName(s32 index);
    virtual ~EntryMenu();
};

/* sizeof is 0x200. */

/* ---- The owners of the menus ----------------------------------------------------------------------------------------- */

/* Opens the menu of a room over the stage. */
struct GalleryLauncher : ModalScreen {
    enum Room { EXHIBITS = 0, THEATER = 1, GAMES = 2, TUTORIALS = 3 };

    GalleryMenu *menu;              /* 0x08: null while it is closed */
    s32 room;                       /* 0x0C */
    void *unknown_10;               /* 0; set with Reference_set */
    s32 isOpen;                     /* 0x14 */

    virtual ~GalleryLauncher();
    virtual void draw();            /* does nothing: the menu draws itself in update */
    virtual void update();
};

/* sizeof is 0x18. */

struct EntryScene : GameScene {
    bool isEntered;                 /* 0x04: SceneSwitch_update sets it after begin */
    EntryMenu menu;                 /* 0x10 */
    simd::Octaword object;          /* 0x210 */
    bool startsMusic;               /* 0x230: that of the station; false when the station has started it already (probably) */

    virtual void begin();
    virtual s32 end();
    virtual GameScene *update();
    virtual ~EntryScene();
};

/* sizeof is 0x240. */

struct BookScene : GameScene {
    bool isEntered;                 /* 0x04: SceneSwitch_update sets it after begin */
    ModalScreen *book;              /* 0x08: from MonkeyBook_create */
    void *drawList;                 /* 0x0C: draws the scene; an object of another file (ProcessList_construct) */

    virtual void begin();
    virtual s32 end();
    virtual GameScene *update();
    virtual ~BookScene();
};

/* sizeof is 0x10. */

extern "C" {
GalleryLauncher *GalleryLauncher_create(s32 room);
/* The scene for the object with this name. */
GameScene *gallery_createScene(const simd::Octaword *object, bool startsMusic);

/* The next thing (direction 1) or the one before (-1) that the player has; index itself if there is none. The index of a
 * group begins at 0. */
s32 galleryItems_findNext(s32 firstItem, s32 count, s32 index, s32 direction);
/* How many things of a group the player has. */
s32 galleryItems_count(s32 firstItem, s32 count);

/* The folder and the names of the saved games on the memory card. They belong to memory_card, see include/save_names.h. */
const char *saveNames_getFolder(void);
const char *saveNames_getFileFormat(void);
}

#endif
