#ifndef GAME_MENUS_MEMORY_CARD_H
#define GAME_MENUS_MEMORY_CARD_H

/*
 * Saving and loading: the menu of the memory card (MemoryCardMenu), the class that reads and writes the card (McAccess) and
 * the layout of a saved game (SaveData). C++ only.
 *
 * The game keeps up to six saved games in one folder of the card in the first slot of the console:
 *
 *   version     folder             a saved game      (the number is 0 to 5)
 *   Japan       /BISCPS-15096-0    BISCPS-15096-%d
 *   America     /BASCUS-97501-0    BASCUS-97501-%d
 *   Europe      /BESCES-53642-0    BESCES-53642-%d
 *   Korea       /BKSCKA-20062-0    BKSCKA-20062-%d   (the names are in the American and European versions)
 *
 * With them are icon.sys and saru3.ico, which the browser of the console shows. The card needs 119 KB of free space for the
 * first save. include/save_names.h chooses the names by the country of the disc.
 */

#include "game/menus/modal_screen.h"
#include "game/menus/named_layout.h"
#include "game/menus/parts.h"
#include "text_message.h"

/* ---- A saved game ---------------------------------------------------------------------------------------------------- */

enum {
    SAVE_SLOTS = 6,
    SAVE_MAGIC = 0x334753,          /* "SG3" */
    SAVE_WORK_SIZE = 0x10000,       /* the largest state of the game, unpacked */
    SAVE_KB_NEEDED = 119            /* free space for the first save */
};

/*
 * A file with a saved game, 0x2800 bytes. The data is what gzip makes of the state of the player (PlayerStatus_write) and, right
 * behind it, the table of named values getGameValues() (Variables_write). Its first word is the unpacked size.
 */
struct SaveData {
    u32 checksum;                   /* 0x00: CRC-32 of everything behind it */
    u32 magic;                      /* 0x04: SAVE_MAGIC */
    s32 used;                       /* 0x08: 0 for an empty slot */
    s32 size;                       /* 0x0C: bytes of data that are used */
    u8 data[0x27F0];                /* 0x10 */

    bool valid() const { return magic == SAVE_MAGIC && used; }
};

/* sizeof is 0x2800. */

/* ---- The card -------------------------------------------------------------------------------------------------------- */

/* A file in the list of the memory card library (sceMcTblGetDir). */
struct CardTime {
    u8 bytes[8];
};

struct CardFile {
    CardTime created, modified;
    s32 size;                       /* 0x10 */
    u8 pad14[0x20 - 0x14];
    char name[32];                  /* 0x20 */
};

/*
 * The part of the program that talks to the memory card library, one request at a time. It is an object of its own for all
 * menus (D_00771530, made on first use). Each of these starts a request and returns 0 if another one
 * is still running:
 *
 *   MemoryCard_format(job)                         formats the card
 *   MemoryCard_read(job, name, buffer, size)     reads a file
 *   MemoryCard_write(job, name, buffer, size)     writes a file
 *   MemoryCard_makeFolder(job, name)                   makes a folder
 *   MemoryCard_remove(job, name)                   deletes a file
 *   MemoryCard_list(job, name, mode, max, files) lists files
 *   MemoryCard_setFolder(job, folder)                 sets the folder for all names
 *   MemoryCard_update(job)                         every frame: goes on with the request, or looks whether the card was changed
 */
struct CardJob {
    u8 pad00[0x10];
    bool done;                      /* 0x10 */
    u8 pad11[0x20 - 0x11];
    s32 result;                     /* 0x20: of the last request, for a list the number of files; below 0 an error */
    u8 pad24[0x34 - 0x24];
    s32 cardType;                   /* 0x34: CARD_... */
    u8 pad38[0x3C - 0x38];
    s32 freeSpace;                  /* 0x3C: KB */
    u8 pad40[0x44 - 0x40];
    s32 isFormatted;                /* 0x44 */
};

enum {
    CARD_UNKNOWN = -1,              /* it has not been looked at yet */
    CARD_PS2 = 2                    /* every other value: no card that the game can use */
};

enum {
    CARD_NOT_FOUND = -4,            /* there is no such file or folder */
    CARD_NOT_EMPTY = -6             /* the folder is not empty */
};

/* What was made with gzip: the address and the size (class GZDeflator). */
struct GZDeflator {
    void *data;
    s32 size;
};

/*
 * Reads and writes the saved games. The original is McAccess in a nameless namespace; initialize and decodeData are
 * original names, too. When the menu opens, initialize packs the present state of the game; that is what is saved. To show
 * what is in a slot the menu loads it into the running game, and brings the packed state back afterwards.
 */
struct McAccess {
    enum Operation {
        READ,                       /* all slots, for the menu */
        READ_AT_START,              /* the same when the game starts */
        SAVE,
        LOAD
    };

    enum Step {
        IDLE,
        LIST_FILES,
        CHECK_FILES,
        WRITE_ICON,
        TRANSFER,                   /* reads or writes one slot after the other */
        WRITE_ICON_SYS,
        LOADED,                     /* loading begins here: the slot has been read before */
        SAVED,
        CHECK_SAVES                 /* replaces damaged saved games by empty ones */
    };

    struct Slot {
        SaveData *save;
        u8 isPresent;               /* the file is on the card */
        u8 isRead;
        u8 isDirty;                 /* the next save writes it: it was missing or damaged */
        u64 modified;               /* 0x08: the time on the card */
    };

    enum { BAD_REQUEST = -4649 };   /* the error if the card was busy */

    s32 operation;                  /* 0x00 */
    s32 step;                       /* 0x04 */
    s32 unknown_08;                 /* -1, never read */
    s32 slot;                       /* 0x0C: the slot to save or load */
    CardFile *files;                /* 0x10: what is on the card, up to 10; null before initialize */
    CardFile *chosen;               /* 0x14: the file of the slot, or null; never read */
    s32 fileCount;                  /* 0x18: never read */
    void *iconSys;                  /* 0x1C: icon.sys and saru3.ico as they have to be on the card */
    s32 iconSysSize;
    void *icon;                     /* 0x24 */
    s32 iconSize;
    GZDeflator *gameState;          /* 0x2C: the state of the game when the menu was opened, packed */
    u8 *work;                       /* 0x30: SAVE_WORK_SIZE bytes */
    bool *loaded, *saved;           /* 0x34: set after a game was loaded or saved */
    u8 endsStage;                   /* 0x3C: IN_STAGE: a stage is running; after loading, stageCommand_restartGame asks it to end */
    u8 isGameOnCard;                /* 0x3D: both icon files are there */
    u8 hasIcon, hasIconSys;         /* 0x3E */
    s32 error;                      /* 0x40: from the library, or BAD_REQUEST */
    Slot slots[SAVE_SLOTS];         /* 0x48 */
};

/* ---- Parts of the menu ----------------------------------------------------------------------------------------------- */

/* The pictures of the menu, /etc/memorycard. */
enum { LAYER_MENU = 0x1D, LAYER_CARD = 0x1E };

/* Chooses between leaving, saving and loading. */
struct MethodSelect {
    enum Method { RETURN, SAVE, LOAD, METHODS };

    u8 isOpen;
    u8 canReturn, canSave, canLoad; /* 0x01: the others are dark and are skipped */
    Pointer *pointer;               /* 0x04 */
    NamedLayout *layout;            /* 0x08: with the parts "ret", "save", "load" */
    TextMessage *message;           /* 0x0C: says what the choice does */
    s32 method;                     /* 0x10: the chosen one */
    f32 frame;                      /* 0x14: of the picture that grows, 0 to 10 */
};

/*
 * The six slots and what is in the chosen one. The name is from the text "void <unnamed>::DataSelect::updatePlayInfo()".
 */
struct DataSelect {
    u8 isOpen;
    McAccess *card;                 /* 0x04 */
    Pointer *pointer;               /* 0x08 */
    NamedLayout *base;              /* 0x0C: ui_memcard_base with the parts "mem1" to "mem6" */
    NamedLayout *main;              /* 0x10: ui_memcard_main: play time, stage, percent, monkeys, lives, chips */
    NamedLayout *survival;          /* 0x14: ui_memcard_survival: play time and stage of the survival mode */
    TextMessage playerName;         /* 0x20: or that there is no saved game */
    s32 slot;                       /* 0x70: -1 before the first choice */
    s32 percent;                    /* 0x74: how much of the game is done; 0 in survival mode */
#ifndef VERSION_SCPS_15096
    bool isSurvival;                /* 0x78: not in the Japanese version */
#endif
};

/* A window with a yes and a no. YesNoWindow_isClosed: has it closed? YesNoWindow_getAnswer: 0 for yes, 1 for no, 2 for cancel. */
struct YesNoWindow;

/* A question with yes and no. */
struct SavePrompt {
    enum Question {
        PLAY,                       /* go on without a card? Only at the start of the game */
        FORMAT,
        SAVE,
        OVERWRITE,
#ifndef VERSION_SCPS_15096
        OVERWRITE_MAIN,             /* a survival game over a saved main game (mc_overwrite_confirm_s) */
        OVERWRITE_SURVIVAL,         /* the main game over a saved survival game (mc_overwrite_confirm_m) */
#endif
        LOAD,
        EXIT                        /* leave without saving? Only in SAVE_ONLY */
    };

    Pointer *pointer;
    YesNoWindow *window;            /* 0x04 */
    NamedLayout *layout;            /* 0x08: ui_memcard_yesno with the parts "yes1" and "no1" */
    TextMessage *message;           /* 0x0C */
    s32 question;                   /* 0x10 */
    bool isYes;                     /* 0x14: where the pointer is */
};

/* ---- The menu -------------------------------------------------------------------------------------------------------- */

/*
 * The menu of the memory card. sizeof is 0x560.
 *
 * It opens itself in the first draw. CARD_CHECK looks for a card, warns if there is none or if it is full, reads the saved
 * games for what they unlock, and closes itself. The others ask what to do, read the card, let the player choose a slot,
 * ask once more, and save or load.
 */
struct MemoryCardMenu : ModalScreen {
    /* What the menu was made for. */
    enum Purpose {
        IN_STAGE,                   /* the object "memorycard" of a stage: return, save or load */
        CARD_CHECK,                 /* when the game starts: nothing to choose */
        SAVE_ONLY,                  /* after a stage and after the end of the game */
        LOAD_ONLY                   /* from the title screen: return or load */
    };

    enum State {
        OPENING,                    /* waits for the window; CARD_CHECK also until the library knows the card */
        ACCESS,                     /* McAccess works */
        CHOOSE_METHOD,
        CHOOSE_SLOT,
        QUESTION,
        BEGIN_ACCESS,               /* after a yes: begins to save or load, if the card is still there */
        FORMATTING,
        FAILED,                     /* shows nextText; a button leads back to CHOOSE_METHOD */
        GAME_LOADED,                /* the same, then hands the game over and closes */
        GAME_SAVED,                 /* the same, then closes */
#ifndef VERSION_SCPS_15096
        OTHER_MODE,                 /* says that the slot has a game of the other mode; then QUESTION */
#endif
        COMPLETE,                   /* a picture for the player who saved a game with 100 percent; not in SAVE_ONLY */
        CLOSED
    };

    bool isOpen;                    /* 0x006: everything is loaded */
    s32 state;                      /* 0x008 */
    bool isNewState;                /* 0x00C: the state still has to set itself up */
    s32 purpose;                    /* 0x010 */
    bool *loaded, *saved;           /* 0x014: given by the owner: what happened */
    s32 unknown_1C;                 /* 0, never read */
    f32 seconds;                    /* 0x020: COMPLETE stays at least 1 second */
    bool hasSpoken;                 /* 0x024: the voice of COMPLETE */
    const char *nextText;           /* 0x028: a message mc_..., or null when it is shown */
    bool ownsLayer;                 /* 0x02C: layer 1 was made here */
    TextMessage message;            /* 0x030: at the bottom */
    TextMessage warning;            /* 0x080: at the top, only for CARD_CHECK */
    MethodSelect methods;           /* 0x0D0 */
    DataSelect slots;               /* 0x0F0 */
    SavePrompt prompt;              /* 0x170 */
    McAccess card;                  /* 0x188 */
    NamedLayout base;               /* 0x230 */
    NamedLayout main;               /* 0x290 */
    NamedLayout survival;           /* 0x2F0 */
    NamedLayout window;             /* 0x350 */
    NamedLayout help;               /* 0x3B0: which button does what */
    NamedLayout yesNo;              /* 0x410 */
    NamedLayout returnSave;         /* 0x470: ui_memcard_retsave */
    Pointer pointer;                /* 0x4D0 */
    s32 unknown_530[(0x560 - 0x530) / 4]; /* an object of YesNoAnswers_construct, not used here */

    virtual ~MemoryCardMenu();
    virtual void draw();
    virtual void update();
};

/* ---- The scenes ------------------------------------------------------------------------------------------------------ */

/*
 * A scene of the game: field, title, film mode, this menu. The main loop calls begin once and update in each frame; update
 * returns the next scene, or null as long as this one goes on.
 */
struct GameScene {
    virtual void begin() = 0;
    virtual s32 end() = 0;          /* how the change happens (SceneSwitch_update): 0 at once, 1 at once after waiting for the
                                     * drawing, 2 in the next frame */
    virtual GameScene *update() = 0;
    virtual ~GameScene();
};

/* The question whether to save, between two stages. Afterwards the stage with the given name begins. */
struct SaveQueryScene : GameScene {
    bool isEntered;                 /* 0x04: SceneSwitch_update sets it after begin */
    simd::Octaword stage;           /* 0x10: "secret_..." is a scene of secrets; SecretScene_create gets the rest of the name */
    ModalScreen *menu;              /* 0x30 */

    virtual void begin();
    virtual s32 end();
    virtual GameScene *update();
    virtual ~SaveQueryScene();
};

/* sizeof is 0x40, as that of the next one. */

/* The first scene of the game: checks the memory card. Then come the logos (PublisherLogoScene_create). */
struct MemoryCardCheckScene : GameScene {
    bool isEntered;                 /* 0x04: SceneSwitch_update sets it after begin */
    u8 pad08[0x30 - 0x08];
    ModalScreen *menu;              /* 0x30 */
    u8 pad34[0x40 - 0x34];

    virtual void begin();
    virtual s32 end();
    virtual GameScene *update();
    virtual ~MemoryCardCheckScene();
};

struct StatusMarshaler;

extern "C" {
/* The four menus. The caller switches them on with isActive. */
MemoryCardMenu *memoryCard_createInStage();
MemoryCardMenu *memoryCard_createSaveQuery();
MemoryCardMenu *memoryCard_createForLoading(bool *loaded);  /* the only one that tells its owner whether a game was loaded */
MemoryCardMenu *memoryCard_createStartCheck();
void MemoryCardMenu_construct(MemoryCardMenu *self, s32 purpose, bool *loaded, bool *saved);

/* The game that the player loaded, or null: the next scene switch takes it, applies it and deletes it. */
StatusMarshaler *memoryCard_takeLoadedGame();

SaveQueryScene *SaveQueryScene_create(const simd::Octaword *stage);
GameScene *MemoryCardCheckScene_create();
}

#endif
