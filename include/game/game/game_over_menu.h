#ifndef GAME_GAME_GAME_OVER_MENU_H
#define GAME_GAME_GAME_OVER_MENU_H

/*
 * The screen "game over": monkeys with things in their hands run in a circle around the television, which shows the boy or the girl.
 * The camera moves back, the words appear, and after a button the player is asked whether he wants to save.
 */

#include "game/screen/menu_parts.h"
#include "game/screen/layout_set.h"

#ifdef __cplusplus

struct Actor;                       /* a model with motions (area models) */
struct SaveDialog;
struct Sprite;

/* A number for an effect that runs; it becomes invalid when the effect ends. */
struct EffectHandle {
    s16 index, serial;              /* -1: none */

    EffectHandle() : index(-1), serial(-1) {}
};

/* matching device: a vector with a constructor, because the original has the empty loop that calls it for each. */
struct PointVector {
    simd::Floats floats;

    PointVector() {}
};

/* A vector whose numbers are reached by index; the code is in the source. */
struct VectorPart;

struct IndexedVector {
    u128 quad;

    inline VectorPart operator[](s32 index);
};

/* matching device: with the bytes beside it the compiler reads the pointer again after every other store. */
union MonkeySlot {
    Actor *actor;
    char bytes[4];
};

enum { GAME_OVER_MONKEYS = 4 };     /* room for four; three are made */

struct GameOverMenu : TaskList {
    LayoutSet layouts;              /* 0x238: 0 the background, 1 the words, 2 "push start", 3 not shown */
    s32 unknown_740;
    f32 cameraTime;                 /* 0x744: seconds for the way of the camera */
    IndexedVector cameraPosition;            /* 0x750 */
    u128 cameraTarget;              /* 0x760: what it looks at */
    IndexedVector cameraGoal;                /* 0x770: where it moves to */
    u128 cameraTargetGoal;          /* 0x780: set, but not used */
    IndexedVector cameraStep;                /* 0x790: each frame */
    u8 unknown_7A0[0x10];
    MonkeySlot monkeys[GAME_OVER_MONKEYS];  /* 0x7B0 */
    u8 unknown_7C0[0x10];
    EffectHandle lamps[GAME_OVER_MONKEYS];  /* 0x7D0: an effect that each monkey carries */
    f32 angles[GAME_OVER_MONKEYS];          /* 0x7E0: where on the circle the point is that it follows */
    PointVector points[GAME_OVER_MONKEYS];  /* 0x7F0: that point */
    SaveDialog *dialog;             /* 0x830 */
    f32 timeLeft;                   /* 0x834: seconds; only the demonstration version ends by itself */
    f32 fade;                       /* 0x838: 1.0 all is visible, 0.0 black */
    f32 fadeTime;                   /* 0x83C: seconds for the whole way; below 0 it gets darker */
    bool fading;                    /* 0x840 */
    bool running;                   /* 0x841: the monkeys run */
    Sprite *shade;                  /* 0x844: a black picture over everything */
    f32 shadeOpacity;               /* 0x848: when it is dark, 128 is opaque */
    s32 voice;                      /* 0x84C: the sound of the first words, which a button ends */

    GameOverMenu();
    virtual ~GameOverMenu();
    void run(Task *task);
    void moveCamera(Task *task);
    inline bool hasPassedGoal(s32 i);
};                                  /* 0x850 */

#endif

#endif
