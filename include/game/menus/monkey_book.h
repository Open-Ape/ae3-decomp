#ifndef GAME_MENUS_MONKEY_BOOK_H
#define GAME_MENUS_MONKEY_BOOK_H

/*
 * The book with all monkeys of the game. The player chooses a stage with left and right, then one of its monkeys with up and
 * down, and can look at that one in a large picture. C++ only.
 *
 *   MonkeyBook       the screen; it decides what the controller does
 *     MonkeyPreview  the picture in the middle: the monkey in its place in the stage, drawn into a texture
 *     MonkeyPage     the properties of the chosen monkey, around that picture
 *     MonkeyList     the names of the monkeys of the stage, seven at a time, and the models of the chosen one
 *     StageChooser   the picture and the name of the stage, and the help for the buttons
 *
 * A monkey that is not caught yet is called "unknown_monkey" in the list, and its figure is black. The stages come from
 * monkeyBook_stageNames; one without a caught monkey is left out. Neither is so for
 * the stages that bookStage_isRevealed names: they show all their monkeys.
 *
 * The files are in /etc/monkeybook/viewer: one for each stage (StageMonkeys) and one for each monkey, with its model, its picture
 * of the stage and a small XML text that says where the camera and the monkey are (BookPlacement).
 */

#include "game/menus/modal_screen.h"
#include "game/menus/named_layout.h"

struct Model;                       /* an animated figure in the scene, 0x180 bytes */

/* ---- The monkeys ----------------------------------------------------------------------------------------------------- */

/* What monkeydb.xml says about a monkey. The words in quotes are the names of its attributes. sizeof is 0x70. */
struct MonkeyInfo {
    u8 pad00[0x20];
    simd::Octaword attack;          /* 0x20: "abil" (probably); MonkeyDescription_getAbilityNumber gives its number */
    s32 number;                     /* 0x40: "idx" */
    s32 alert;                      /* 0x44: "alert"; this and the next three are marks from 0 to 5 */
    s32 speed;                      /* 0x48: "spd" */
    s32 aggression;                 /* 0x4C: "aggr" */
    s32 temper;                     /* 0x50: "mad" */
    s32 pants;                      /* 0x54: "col", the color */
    s32 birthMonth, birthDay;       /* 0x58: "birth" */
    bool isCharmed;                 /* 0x60: "charm"; shows the sign "sayaka", so probably charmed by the girl */
};

/* All of them; MonkeyDB_find finds one by its number. */
struct MonkeyDB {
    s32 count;
    MonkeyInfo *monkeys;
};

/* One monkey of a stage. */
struct StageMonkey {
    s32 number;                     /* as in MonkeyInfo and in PlayerStatus */
    s32 unknown_04;
};

struct StageMonkeyList {
    StageMonkey *monkeys;           /* 0x00 */
    s32 count;                      /* 0x04 */
};

/* ---- The small XML text of a monkey ---------------------------------------------------------------------------------- */

/* The base of all readers of XML in the game. */
struct XmlReader {
    const void **vtable;
    void *parser;                   /* 0x04: of the library expat */
};

/* Where the camera and the monkey are in the picture of the stage. It is a reader that is filled while it reads. sizeof is 0xA0. */
struct BookPlacement : XmlReader {
    enum Element { NAME = 0, TRANSLATION = 1, QUATERNION = 2, SCALE = 3, ATTRIBUTE = 4 };
    enum Object { NOTHING = -1, CAMERA = 0, MONKEY = 1 };

    s32 element;                    /* 0x08: Element: the last one that began; -1 at first */
    s32 object;                     /* 0x0C: Object: the one that the file talks about */
    s32 attribute;                  /* 0x10: how many attributes of the object were read */
    f32 roll;                       /* 0x14: of the camera */
    u8 pad18[0x20 - 0x18];
    simd::Vector eye;               /* 0x20: the place of the camera */
    simd::Vector target;            /* 0x30: where it looks; stands as "scale" in the text */
    simd::Vector position;          /* 0x40: of the monkey */
    simd::Vector scale;             /* 0x50 */
    simd::Vector direction;         /* 0x60: the z axis, turned by the rotation */
    simd::Vector rotation;          /* 0x70: a quaternion */
    simd::Octaword motion;          /* 0x80: the name of its motion */
};

struct BookMatrix {
    simd::Vector x, y, z, position;
};

/* ---- The parts of the book ------------------------------------------------------------------------------------------- */

struct MonkeyPreview;

/* What the scene asks for when it draws into the texture of the preview. */
struct BookPreviewView {
    const void **vtable;            /* isOpen, getEye, setupCamera, getTarget */
    MonkeyPreview *preview;         /* 0x04 */
};

/* sizeof is 0x50. */
struct MonkeyPreview {
    simd::Vector eye;               /* 0x00: as in BookPlacement, for the present monkey */
    simd::Vector target;            /* 0x10 */
    f32 roll;                       /* 0x20 */
    bool isOpen;                    /* 0x24 */
    void *buffer;                   /* 0x28: the texture "tim2_%08x", 512 x 448 */
    s32 texture;                    /* 0x2C: its number; -1: none */
    BookPreviewView view;           /* 0x30 */
    s32 x, y;                       /* 0x38: where it is drawn, in 1/16 pixels; 0x8000 is the middle of the screen */
    s32 width, height;              /* 0x40: the same */
    bool isShown;                   /* 0x48: true: it becomes lighter; false while the next monkey is loaded */
    u32 color;                      /* 0x4C: ABGR; 0x80000000 is black, 0x80808080 the full picture */
};

/* A picture that is unpacked in the background (Ipicture). sizeof is 0x18. */
struct BookImage {
    s32 unknown_00;
    s32 texture;                    /* 0x04 */
    s32 request;                    /* 0x08: -1: none is running */
    s32 width, height;              /* 0x0C */
    bool isReady;                   /* 0x14 */
    bool converts;                  /* 0x15 */
};

/* The layout "sd_film". sizeof is 0xD0. */
struct MonkeyPage : NamedLayout {
    MonkeyPreview *preview;         /* 0x60 */
    BookImage images[2];            /* 0x64: the stage behind the monkey: one is shown while the other is unpacked */
    s32 shownImage, nextImage;      /* 0x94 */
    bool isOpen;                    /* 0x9C */
    s32 unknown_A0;                 /* a value from the file, not used here */
    s32 nameText;                   /* 0xA4: "ape_name%d" */
    s32 noteText;                   /* 0xA8: "ape_note%d" */
    s32 birthdayText;               /* 0xAC */
    bool isVisible;                 /* 0xB0: step MonkeyBook::LOOKING */
    bool isLarge;                   /* 0xB1: the picture over the whole screen without texts; SELECT changes it */
    bool hidesAttack;               /* 0xB2: in the stages with a boss */
    s32 monkey;                     /* 0xB4: its number; -1: none */
    MonkeyDB *database;             /* 0xB8 */
    MonkeyInfo *info;               /* 0xBC */
    f32 filmTime;                   /* 0xC0: frame of the parts "film", 0 to 241 */
    f32 arrowTime;                  /* 0xC4: frame of the parts "arrow", 0 to 61 */
    s32 count, index;               /* 0xC8: for the scroll bar: monkeys of the stage, place of this one */
};

/* Up to 16 files of monkeys with a model for each. The functions are MonkeyPacks_construct to MonkeyPacks_getXmlSize. sizeof is 0xC8. */
struct MonkeyModels {
    s32 archive;                    /* 0x00 */
    s32 count;                      /* 0x04: 1 in the book */
    s32 monkeys[16];                /* 0x08: numbers; -1: free */
    Model *models[16];              /* 0x48 */
    u8 pad88[0xC8 - 0x88];
};

/* A picture that is made at run time (Tim2). */
struct BookCursorImage {
    u32 pixels;                     /* 0x00: their address */
    u8 pad04[4];
};

/* The layout "sd_scroll". sizeof is 0x1A0. */
struct MonkeyList : NamedLayout {
    enum { ROWS = 7 };

    struct Row {
        s32 nameText;               /* "ape_name%d", or "unknown_monkey" */
        s32 roleText;               /* "ape_role%d" */
    };

    BookCursorImage cursorImage;    /* 0x60: "monkeybook_cursor", a plain bar */
    MonkeyPage *page;               /* 0x68 */
    MonkeyPreview *preview;         /* 0x6C */
    StageMonkeyList *stage;         /* 0x70: null while the stage is loaded */
    s32 monkey;                     /* 0x74: the number of the chosen one; MonkeyList_setStage changes it only with onlyCaught */
    MonkeyModels models;            /* 0x78 */
    bool isOpen;                    /* 0x140 */
    s32 index;                      /* 0x144: the chosen monkey of the stage */
    s32 top;                        /* 0x148: the first row that is seen */
    Row rows[ROWS];                 /* 0x14C */
    UiSprite *cursor;               /* 0x184: the bar behind the chosen row */
    s32 loadedMonkey;               /* 0x188: the one whose file is loaded or on its way; -1: none */
    s32 slot;                       /* 0x18C: its place in models; -1: none */
    Model *figure;                  /* 0x190: a second model of it beside the list; black while it is not caught */
    u8 pad194[0x19C - 0x194];
    bool isVisible;                 /* 0x19C: step MonkeyBook::CHOOSING_MONKEY */
    bool showsAll;                  /* 0x19D: as if all monkeys were caught, see bookStage_isRevealed */
    bool skipsUnknown;              /* 0x19E: up and down go to the next caught monkey */
    bool hidesAttack;               /* 0x19F: for MonkeyPage */
};

/* The file of a stage: its picture and its name, which leads to its monkeys. sizeof is 0x50. */
struct StageMonkeys {
    enum State { IDLE = 0, LOADING = 1 };

    bool isOpen;                    /* 0x00 */
    s32 state;                      /* 0x04 */
    s32 archive;                    /* 0x08 */
    s32 stage;                      /* 0x0C: number in monkeyBook_stageNames; -1: none */
    s32 texture;                    /* 0x10: the picture; -1: none */
    simd::Octaword name;            /* 0x20: the name of the picture from its sixth letter to the dot */
    StageMonkeyList *list;          /* 0x40 */
};

/* sizeof is 0x1F0. */
struct StageChooser {
    enum { FILES = 2 };

    MonkeyList *list;               /* 0x00 */
    StageMonkeys files[FILES];      /* 0x10: the present stage and the one before; the next goes into the other */
    bool isOpen;                    /* 0xB0 */
    s32 current;                    /* 0xB4: the one of the two that is shown */
    NamedLayout title;              /* 0xB8: "sd_title" */
    NamedLayout names;              /* 0x118: "sd_ch_stage": the stage and its neighbours */
    NamedLayout help;               /* 0x178: "sd_help": what the buttons do */
    bool isLoading;                 /* 0x1D8: the list still waits for the monkeys of the stage */
    u32 color;                      /* 0x1DC: of the picture: 0x80505050 (darker) behind the list; not used in the PAL version */
    bool isLooking;                 /* 0x1E0: step MonkeyBook::LOOKING, which has other buttons */
};

/* sizeof is 0x4D0. */
struct MonkeyBook : ModalScreen {
    enum Step {
        CHOOSING_STAGE = 0,
        CHOOSING_MONKEY = 1,
        LOOKING = 2,                /* the large picture and the properties */
        UNUSED_3 = 3,
        CLOSING = 4                 /* the next update ends the screen */
    };

    s32 unknown_08;                 /* 0x08: 0 */
    bool isOpen;                    /* 0x0C */
    s32 stageArchive;               /* 0x10: stage_tm2.bin */
    f32 waitTime;                   /* 0x14: seconds, 1 at first; counted down, not used otherwise */
    s32 step;                       /* 0x18: Step */
    MonkeyDB *database;             /* 0x1C */
    MonkeyPreview preview;          /* 0x20 */
    MonkeyPage page;                /* 0x70 */
    MonkeyList list;                /* 0x140 */
    StageChooser stages;            /* 0x2E0 */

    virtual ~MonkeyBook();
    virtual void draw();
    virtual void update();
};

enum { BOOK_STAGES = 27 };

extern "C" {
extern const char *monkeyBook_stageNames[BOOK_STAGES];  /* "zero" to "specter1" */
extern const s16 monkeyBook_withoutShadow[];            /* numbers of monkeys, up to a 0 */
extern simd::Octaword monkeyBook_worldName;             /* "monkeybook": the scene that is drawn into the preview */
extern s32 monkeyPage_pantsPictures[8];                 /* the picture of the part "pants" for each color */

s32 monkeyBook_hasShadow(s32 monkey);
bool bookStage_isBoss(u32 stage);
s32 bookStage_isRevealed(u32 stage);
bool bookStage_isListed(u32 stage);
u32 bookStage_findNext(u32 stage, u8 upwards);
s32 monkeyBook_ignoreValue(const void *value);

s128 BookPlacement_parseVector(BookPlacement *self, const char *text);
void BookPlacement_applyToModel(BookPlacement *self, Model *model, u8 playsMotion);

MonkeyBook *MonkeyBook_create();
void MonkeyBook_construct(MonkeyBook *self) throw();
void MonkeyBook_open(MonkeyBook *self);
void MonkeyBook_close(MonkeyBook *self);
void MonkeyBook_draw(MonkeyBook *self);
void MonkeyBook_update(MonkeyBook *self);

void NamedLayout_destruct(NamedLayout *self);
void bookCursor_free(BookCursorImage *image);

void MonkeyPreview_open(MonkeyPreview *self, s32 width, s32 height);
void MonkeyPreview_close(MonkeyPreview *self);

void MonkeyPage_construct(MonkeyPage *self, MonkeyPreview *preview);
void MonkeyPage_open(MonkeyPage *self, const char *folder, s32 layer, MonkeyDB *database);
void MonkeyPage_close(MonkeyPage *self);
void MonkeyPage_draw(MonkeyPage *self);
void MonkeyPage_update(MonkeyPage *self);
void MonkeyPage_makeTexts(MonkeyPage *self);
void MonkeyPage_removeTexts(MonkeyPage *self);
s32 MonkeyPage_loadPicture(MonkeyPage *self, void *picture);

void MonkeyList_construct(MonkeyList *self, MonkeyPage *page, MonkeyPreview *preview);
void MonkeyList_open(MonkeyList *self, const char *folder, s32 layer);
void MonkeyList_close(MonkeyList *self);
void MonkeyList_draw(MonkeyList *self);
void MonkeyList_update(MonkeyList *self);
void MonkeyList_setStage(MonkeyList *self, StageMonkeyList *stage, s32 onlyCaught);
void MonkeyList_makeTexts(MonkeyList *self);
void MonkeyList_removeTexts(MonkeyList *self);
void MonkeyList_showTexts(MonkeyList *self);
#ifndef VERSION_SCPS_15096
void MonkeyList_removeModel(MonkeyList *self);
#endif

void StageMonkeys_update(StageMonkeys *self, bool waits);
s32 StageMonkeys_request(StageMonkeys *self, s32 stage);
void StageMonkeys_release(StageMonkeys *self);
void StageMonkeys_free(StageMonkeys *self);

void StageChooser_construct(StageChooser *self, MonkeyList *list);
void StageChooser_open(StageChooser *self, s32 archive, const char *folder, s32 layer);
void StageChooser_close(StageChooser *self);
void StageChooser_draw(StageChooser *self);
void StageChooser_update(StageChooser *self);
void StageChooser_showNames(StageChooser *self, s32 stage);
}

#endif
