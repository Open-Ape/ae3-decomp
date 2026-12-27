#ifndef GAME_GAME_TRANSMITTERS_H
#define GAME_GAME_TRANSMITTERS_H

/*
 * Transmitters: the things in an area that the Monkey Radar can find. Every monkey, every way to another area and so on says in
 * each frame anew what it is, how it is called and where it is (transmitters_add). Afterwards the list is open to the readers:
 *
 *     for (s32 i = 0; i < transmitters_count; ++i)
 *         ... transmitters_get(i) ...
 *
 * They are the radar in the player's hand, the maps on the screen (car, mini game), an enemy that looks for the nearest monkey,
 * the player of the mini game, whom the monkeys push away, and the player in the costume of the monkey. Between
 * transmitters_clear and transmitters_publish the list is empty for them.
 *
 * The word comes from the game: the data of its doors name the kinds Transmitter::TYPE_AREA and Transmitter::TYPE_BANANA.
 *
 * The second half of the file finds the new gadget or costume that the player gets before a new stage.
 *
 * For C and C++. docs/game/game/transmitters.md tells more.
 */

#include "game/types.h"

typedef enum TransmitterKind {
    TRANSMITTER_MONKEY = 1,         /* a monkey that can be caught, also one that leads a boss fight */
    TRANSMITTER_HIDDEN_MONKEY = 2,  /* one that cannot be caught yet: it sits in a robot or a car, or a generator will make it here */
    TRANSMITTER_AREA = 3,           /* the way to another area; the name is that of the area */
    TRANSMITTER_LOST_GADGET = 4,    /* the club or the net that the player has lost */
    TRANSMITTER_BANANA = 5          /* a second entry of some ways to another area; its name has "_b" behind that of the area. Only for
                                     * the player in the costume of the monkey: he sees a sign when it is in front of him
                                     * (ApeAction_lookForSpot). The radar does not show it */
} TransmitterKind;

typedef struct Transmitter {
    SimdOctaword name;              /* 0x00 */
    SimdVector matrix[4];           /* 0x20: where it is: three axes and the position */
    s32 kind;                       /* 0x60: TransmitterKind */
} Transmitter;                      /* 0x70 */

/* The gadget or the costume that the player gets before a stage. Both numbers are 0 if there is none. */
typedef struct NewEquipment {
    s32 gadget;                     /* 0x00: its number in PlayerStatus::gadgets, or 0 */
    s32 costume;                    /* 0x04: its number in PlayerStatus::costumes, or 0 */
    SimdOctaword tutorial;          /* 0x10: the area where its use is practised: "tg_...", "tb_..." */
} NewEquipment;                     /* 0x30 */

#ifdef __cplusplus
extern "C" {
#endif

void transmitters_create(void);     /* when an area is loaded */
void transmitters_destroy(void);    /* when it is left */

/* The frame: clear, then add from the preDraw of the objects, then publish. */
void transmitters_clear(void);
void transmitters_add(s32 kind, const SimdOctaword *name, const SimdVector *matrix);
void transmitters_publish(void);

/* The finished list. */
extern s32 transmitters_count;
Transmitter *transmitters_get(s32 index);
Transmitter *transmitters_find(const SimdOctaword *name);       /* 0: there is no such entry */

/* One entry can be followed by a camera. */
void transmitters_watch(const SimdOctaword *name);              /* the name has to be in the list */
#ifdef __cplusplus
struct WatchedTarget *transmitters_getWatched(void);
#endif

/* What the player gets before the stage to which this area belongs. */
void findNewEquipment(NewEquipment *out, const SimdOctaword *area);
/* It is now one of the player's things. */
void giveNewEquipment(const NewEquipment *equipment);

#ifdef __cplusplus
}
#endif

#endif
