#ifndef GAME_MENUS_PLAYER_STATUS_H
#define GAME_MENUS_PLAYER_STATUS_H

/*
 * The state of the player that the menus show (playerStatus): lives, gadgets, costumes. A part of it is saved on the memory card.
 */
#include "game/types.h"

/* The four buttons on the right side, each with a gadget. */
enum Button {
    BUTTON_CIRCLE = 0,
    BUTTON_CROSS = 1,
    BUTTON_SQUARE = 2,
    BUTTON_TRIANGLE = 3
};

enum {
    BUTTONS = 4,
    GADGETS = 7,                /* their numbers go from 1 to 7 */
    COSTUME_PLACES = 8,         /* the lists below have a place for number 0, "none", and the gadgets four more at the end */
    GADGET_PLACES = 12,
    SHELL_KINDS = 3,
    MONKEYS = 570,
    COLLECTED_ITEMS = 259
};

enum { PLAYER_BOY = 0, PLAYER_GIRL = 1 };      /* PlayerStatus::character */

/* What the player has of a costume or gadget. A menu shows a locked one as a question mark. */
enum Owned {
    ITEM_LOCKED = 1,
    ITEM_OWNED = 2
};

/* The gadgets by number. */
enum Gadget {
    GADGET_NONE = 0,            /* an empty button */
    GADGET_CLUB = 1,
    GADGET_NET = 2,
    GADGET_RADAR = 3,
    GADGET_HOOP = 4,
    GADGET_SLINGSHOT = 5,
    GADGET_CAR = 6,
    GADGET_FLYER = 7
};

/* The costumes by number. Our comments also call them forms. A type of its own is needed: the compiler may then move reads of
 * it over other stores. */
enum Costume {
    COSTUME_NONE = 0,
    COSTUME_KNIGHT = 1,
    COSTUME_COWBOY = 2,
    COSTUME_NINJA = 3,
    COSTUME_MAGICIAN = 4,
    COSTUME_MONK = 5,
    COSTUME_HERO = 6,
    COSTUME_MONKEY = 7
};

/* Things in PlayerStatus::collected that a password gives. */
enum CollectedItem {
    ITEM_APETHROW = 133, ITEM_APEFIST = 134, ITEM_MGS = 135,
    ITEM_MGS_THEATER = 256, ITEM_MILLIMON = 257, ITEM_RATCHET = 258
};

#ifdef __cplusplus
/* A number for each thing. Retail reads and writes most of them through a method like this one: with it the loops over the list
 * count an index, with a plain array they would count an address. */
template <s32 COUNT>
struct OwnedList {
    s32 state[COUNT];

    s32 &operator[](s32 i) { return state[i]; }
    const s32 &operator[](s32 i) const { return state[i]; }
};
#define OWNED_LIST(count, name) OwnedList<count> name
#else
#define OWNED_LIST(count, name) s32 name[count]
#endif

/* What the player wears and carries. */
typedef struct PlayerItems {
    enum Costume costume;       /* 0x0C: what the player wears */
    f32 costumeTimeLeft;        /* 0x10: seconds */
    f32 costumeEnergy;          /* 0x14: 100 for one change (one stock) */
    f32 costumeEnergyLimit;     /* 0x18: 100 for each stock that the player can fill */
    OWNED_LIST(COSTUME_PLACES, costumes);       /* 0x1C: by number: ITEM_LOCKED or ITEM_OWNED */
    OWNED_LIST(GADGET_PLACES, gadgets);         /* 0x3C: the same */
    s32 buttons[BUTTONS];       /* 0x6C: the gadget (Gadget) on each button */
} PlayerItems;

/* The offsets are those in the whole object. */
typedef struct PlayerStatus {
    s32 character;              /* 0x00: 0 the boy, 1 the girl */
    s32 lives;                  /* 0x04 */
    f32 energy;                 /* 0x08: 0 to 100, 20 for each cookie */
    PlayerItems items;          /* 0x0C */
    enum Button selected;       /* 0x7C: the button whose gadget is in the hand */
    s32 shell;                  /* 0x80: the chosen kind: 0 without limit, 1 bombs, 2 the ones that find their target */
    s32 shells[SHELL_KINDS];    /* 0x84: how many there are of each kind; -1 for no limit */
    u8 pad90[0xB0 - 0x90];
    s32 unknown_B0;             /* 0xB0: 0 to 3, for genieSongs_select */
    u8 padB4[0xC4 - 0xB4];
    s32 chips;                  /* 0xC4: the money of the game */
    u8 padC8[0xCC - 0xC8];
    b8 caught[MONKEYS];         /* 0xCC: for each monkey of the game */
    u8 collected[COLLECTED_ITEMS];  /* 0x306: what the player has found or bought */
} PlayerStatus;

#endif
