/*
 * playStatus_endStage: a part of src/game/game/play_status.cpp that stays a file of its own.
 * matching device: it needs -fno-strength-reduce and -fforce-addr, for the loop over the pellets.
 */
#include "game/game/play_status.h"
#include "name_compare.h"

typedef simd::Octaword Name;

union NameConstant {
    char text[32];
    Name name;
};

/* All names that the function works with, in the order in which they lie on its stack. Most are used for several things. */
struct Work {
    Name gadgetState, first, second, third, key;
    GameOptions options;
};

extern "C" {
void Octaword_fromText(Name *out, const char *text);
void _ZdlPv(void *);
void _ZdaPv(void *);
/* ValueTable::getName with the place for the name written out: the name is made where it stays. */
void ValueTable_getNameTo(Name *out, ValueTable *self, const Name &key) asm("Variables_getText");
void LoadoutBackup_restoreEquipment(LoadoutBackup *self, PlayerStatus *status);
void LoadoutBackup_restoreCaptures(LoadoutBackup *self, PlayerStatus *status);
void GameOptions_construct(GameOptions *self, ValueTable *values);
/* matching device: declared without its result, which nobody reads here. */
void findSuccessfulFilm(Name *out, ValueTable *values);

#ifdef VERSION_SCPS_15096
/* Not written out in the Japanese version, because it would be the last text of this file there. */
extern const char D_006ED500[];
#define TEXT_LOST D_006ED500
#else
#define TEXT_LOST "lost"
#endif

extern s8 stageBackupsReady;
extern StageBackups stageBackups;
}

static inline s32 lowBit(s32 flag)
{
    return (u32)flag & 1;
}

static inline void setFlag(ValueTable *values, const Name &key)
{
    /* matching device: the number goes into its register before the table. */
    register s32 on asm("a2") = 1;
    values->setNumber(key, on);
}

static inline bool isEmpty(const Name &name)
{
    return emptyName(name.lo) && emptyName(name.hi);
}

static inline bool isTutorial(const LoadoutBackup *loadout)
{
    return (u32)(loadout->mode - GAME_MODE_FIRST_TUTORIAL) < 2;
}

/* A monkey has the net or the club of the player. */
static inline bool isGadgetStolen(ValueTable *stage, Work &work)
{
    return (Octaword_fromText(&work.first, "drop_net_monkey"), stage->getNumber(work.first) >= 0) ||
           (Octaword_fromText(&work.second, "drop_clb_monkey"), stage->getNumber(work.second) >= 0);
}

/* The net or the club lies in an area of the stage. */
static inline bool isGadgetLost(ValueTable *stage, Work &work)
{
    return (Octaword_fromText(&work.first, "drop_net_area"),
            ValueTable_getNameTo(&work.second, stage, work.first), !isEmpty(work.second)) ||
           (Octaword_fromText(&work.key, "drop_clb_area"),
            ValueTable_getNameTo(&work.third, stage, work.key), !isEmpty(work.third));
}

/*
 * The player leaves the stage, by whatever way.
 *
 * "last_gmecha_state" remembers whether a gadget stays behind ("stolen", "lost" or empty). If the stage had a mode of its own,
 * the player gets back what playStatus_beginStage took away; the chips of a time attack or a film are added to those of
 * before. After a film the whole table of the game becomes what it was, except the options, the last quick costume and, if
 * the film was a success, "conte_<stage>" and "theater_flag".
 */
extern "C" void playStatus_endStage()
{
    Work work;
    if (!stageBackupsReady) {
        stageBackupsReady = 1;
        stageBackups.status = 0;
        stageBackups.loadout = 0;
    }
    StageBackups *backups = &stageBackups;
    ValueTable *values = getGameValues();
    ValueTable *stage = getStageValues();
    if (isGadgetStolen(stage, work)) {
        Octaword_fromText(&work.gadgetState, "stolen");
    } else {
        if (isGadgetLost(stage, work))
            Octaword_fromText(&work.gadgetState, TEXT_LOST);
        else {
            work.gadgetState.lo = 0;
            work.gadgetState.hi = 0;
        }
    }
    Octaword_fromText(&work.key, "last_gmecha_state");
    values->setName(work.key, work.gadgetState);

    LoadoutBackup *loadout = backups->loadout;
    if (loadout) {
        PlayerStatus *status = &playerStatus;
        status->energy = loadout->energy;
        status->costumeEnergy = loadout->costumeEnergy;
        PlayerStatus *sameStatus = status;
        /* matching device: a second register for the address, for the calls in the loop. */
        asm("" : "+r"(sameStatus));
        for (s32 i = 0; i < PELLET_KIND_COUNT; ++i)
            PlayerStatus_setPellets(sameStatus, i, loadout->pellets[i]);
        if (isTutorial(loadout)) {
            LoadoutBackup_restoreEquipment(loadout, status);
        } else {
            s32 newChips = status->chips;
            LoadoutBackup_restoreCaptures(loadout, status);
            PlayerStatus_addChips(status, newChips);
        }
        LoadoutBackup *finished = backups->loadout;
        if (finished) {
            if (finished->captured)
                _ZdaPv(finished->captured);
            _ZdlPv(finished);
        }
        backups->loadout = 0;
    }

    static const NameConstant modeKey = {"game_mode"};
    static const NameConstant theaterKey = {"theater_flag"};
    stage = getStageValues();
    work.key = modeKey.name;
    if (stage->getNumber(work.key) != GAME_MODE_FILM)
        return;

    GameOptions &options = work.options;
    GameOptions_construct(&options, values);
#ifndef VERSION_SCPS_15096
    Octaword_fromText(&work.third, "quick_costume_type");
    s32 quickCostume = values->getNumber(work.third);
#endif
    findSuccessfulFilm(&work.third, values);
    backups->status->_restore(true);
    const Name &film = work.third;
    if (!isEmpty(film)) {
        setFlag(values, film);
        work.second = theaterKey.name;
        setFlag(values, work.second);
    }

    Name &key = work.second;
    Name &value = work.first;
    Octaword_fromText(&key, "ruby_flag");
    values->setNumber(key, lowBit(options.ruby));
    Octaword_fromText(&key, "subtitle_flag");
    values->setNumber(key, lowBit(options.subtitles));
    Octaword_fromText(&key, "vibration_flag");
    values->setNumber(key, lowBit(options.vibration));
    Octaword_fromText(&key, "quick_costume_flag");
    values->setNumber(key, lowBit(options.quickCostume));
    Octaword_fromText(&key, "quick_mecha_flag");
    values->setNumber(key, lowBit(options.quickGadget));
    Octaword_fromText(&key, "sound_output_method");
    values->setName(key, options.soundOutput);
    Octaword_fromText(&key, "bgm_volume");
    values->setNumber(key, options.musicVolume);
    Octaword_fromText(&key, "se_volume");
    values->setNumber(key, options.effectsVolume);
    Octaword_fromText(&key, "listen_point");
    values->setName(key, options.listenPoint);
    Octaword_fromText(&key, "reverse_vaxis_flag");
    values->setNumber(key, lowBit(options.reverseVertical));
    Octaword_fromText(&key, "wide_screen_flag");
    values->setNumber(key, lowBit(options.wideScreen));
    Octaword_fromText(&key, "screen_displace");
    value.hi = 0;
    value.lo = options.screenOffset;
    values->setName(key, value);
    Octaword_fromText(&key, "screen_brightness");
    values->setNumber(key, options.brightness);
#ifndef VERSION_SCPS_15096
    Octaword_fromText(&key, "quick_costume_type");
    values->setNumber(key, quickCostume);
#endif
}
