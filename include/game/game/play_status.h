#ifndef GAME_GAME_PLAY_STATUS_H
#define GAME_GAME_PLAY_STATUS_H

/*
 * The state of the game: what the player has (PlayerStatus, in player_status.h) and four tables of named values.
 *
 * A table of values (ValueTable) holds numbers and names under names of up to 31 letters. It is what the scripts and the
 * menus read and write; a value that was never set reads as 0 or as the empty name.
 *
 *   getGlobalValues   "game_initialized", "passwd_ape0", "survival_progress", ...: as long as the program runs
 *   getGameValues     "stage_progress", "enter_<area>", the options, ...: one game, goes into the save
 *   getStageValues    "game_mode", "drop_net_area", ...: from the entry into a stage until the next one
 *   getAreaValues     what the scripts store with area_set_flag: one table for each area of the stage, cleared with the stage
 *
 * The course of a game: playStatus_resetGame, then for each stage playStatus_beginStage, playStatus_enterArea for each further
 * area, and playStatus_endStage. The tutorials, the time attack and the films begin with other equipment or without the
 * caught monkeys; playStatus_beginStage keeps what playStatus_endStage has to give back.
 */

#include "game/types.h"
#include "game/game/player_status.h"

/* The value "game_mode" of getStageValues: why the player is in the stage. */
typedef enum GameMode {
    GAME_MODE_NORMAL = 0,
    GAME_MODE_FIRST_TUTORIAL = 1,   /* a stage tg_... or tb_... on the way to a new stage, which follows */
    GAME_MODE_TUTORIAL = 2,         /* the same, chosen in the travel station, where it leads back to */
    GAME_MODE_TIME_ATTACK = 3,
    GAME_MODE_FILM = 4              /* a film is made in the stage */
} GameMode;

/* A table of named values: numbers, floats (their bits), names, and vectors in the first half of a name. Unset values are 0.
 * The class belongs to the original file tools (area system); each method stands for the function in its asm name. */
typedef struct ValueTable {
    void *values;

#ifdef __cplusplus
    void construct() asm("Variables_construct");
    void destruct() asm("Variables_destruct");
    void clear() asm("Variables_clear");
    s32 write(void *target) asm("Variables_write");               /* to memory; the number of bytes */
    s32 read(const void *source) asm("Variables_read");          /* the number of bytes, negative if the data is wrong */
    s32 getNumber(const simd::Octaword &key) asm("Variables_getNumber");
    void setNumber(const simd::Octaword &key, s32 value) asm("Variables_setNumber");
    simd::Octaword getName(const simd::Octaword &key) asm("Variables_getText");
    void setName(const simd::Octaword &key, const simd::Octaword &value) asm("Variables_setText");
#endif
} ValueTable;

#ifdef __cplusplus

/* A copy of the thirteen options. They lie in getGameValues beside the progress of the game, and so everything that clears
 * or replaces that table keeps them in one of these for the moment. */
struct GameOptions {
    simd::Octaword soundOutput;     /* 0x00 sound_output_method: "stereo", ... */
    simd::Octaword listenPoint;     /* 0x20 listen_point: "camera", ... */
    u128 screenOffset;              /* 0x40 screen_displace: a vector */
    s32 brightness;                 /* 0x50 screen_brightness: the bits of a float, usually 1.0 */
    s32 musicVolume;                /* 0x54 bgm_volume: the bits of a float, 0.0 to 1.0 */
    s32 effectsVolume;              /* 0x58 se_volume: the same */
    u8 ruby;                        /* 0x5C ruby_flag: small letters above the Japanese signs */
    u8 subtitles;                   /* 0x5D subtitle_flag */
    u8 vibration;                   /* 0x5E vibration_flag */
    u8 quickCostume;                /* 0x5F quick_costume_flag */
    u8 quickGadget;                 /* 0x60 quick_mecha_flag */
    u8 reverseVertical;             /* 0x61 reverse_vaxis_flag */
    u8 wideScreen;                  /* 0x62 wide_screen_flag */
};                                  /* 0x70 */

/* Keeps the options while a saved game is loaded over the present one. */
struct OptionsKeeper {
    GameOptions *options;
};

/* A packed copy of all that is saved (getGameValues and playerStatus), made at the beginning of a stage. Giving it back is
 * how the player starts the stage again. The names of the class and its functions are from the game's own messages. */
class PlayStatusBackup {
public:
    PlayStatusBackup();
    ~PlayStatusBackup();
    void _restore(bool valuesOnly); /* valuesOnly: playerStatus stays as it is */

    char *data;                     /* packed with zlib */
    u32 size;
};

/* What the player has to get back after a stage with a mode of its own. */
struct LoadoutBackup {
    s32 mode;                       /* 0x00 GameMode */
    f32 energy;                     /* 0x04 */
    f32 costumeEnergy;              /* 0x08 */
    s32 pellets[PELLET_KIND_COUNT]; /* 0x0C */
    s32 chips;                      /* 0x18 not for the tutorials, like the next one */
    u8 *captured;                   /* 0x1C a copy of PlayerStatus::captured */
    s32 costumes[COSTUME_COUNT];    /* 0x20 only for the tutorials, like the rest */
    s32 buttons[GADGET_BUTTON_COUNT]; /* 0x40 */
    s32 currentButton;              /* 0x50 */
};                                  /* 0x54 */

struct StageBackups {
    PlayStatusBackup *status;
    LoadoutBackup *loadout;         /* 0 in GAME_MODE_NORMAL */
};

/* The values of one area. */
struct AreaValues {
    ValueTable values;
    simd::Octaword area;            /* 0x10 its name */
};                                  /* 0x30 */

/* The areas of the stage that the player has been in, in the order of the first visit. */
struct AreaValuesList {
    AreaValues *areas[16];          /* 0 behind the last one */
    AreaValues *current;            /* 0x40 */
};

extern "C" {
#endif

ValueTable *getGlobalValues(void);
ValueTable *getGameValues(void);
ValueTable *getStageValues(void);
ValueTable *getAreaValues(void);

void playStatus_init(void);                                 /* at the start of the program */
void playStatus_setDefaultOptions(void);
void playStatus_resetGame(void);                            /* a new game; the options stay */
void playStatus_beginStage(const SimdOctaword *area, s32 mode); /* mode: GameMode */
void playStatus_enterArea(const SimdOctaword *area);
void playStatus_restoreStageStart(void);                    /* the player begins the stage again */
void playStatus_endStage(void);

#ifdef __cplusplus

/* Makes the name "<text>_<number>". */
simd::Octaword *makeNumberedKey(simd::Octaword *out, const char *text, s32 number);

}
#endif

#endif
