#ifndef GAME_GAME_WORLD_INFO_H
#define GAME_GAME_WORLD_INFO_H

/*
 * The stages of the game and the areas they consist of: names, music, number of monkeys to catch, times of the time attack.
 * All of it is read from the file worldinfo3 when the game starts and does not change afterwards.
 *
 * A stage is what the player chooses; an area is one map of it. The game keeps the name of the current area
 * (stage_getAreaName), so findArea(stage_getAreaName())->stage is the current stage.
 *
 * For C and C++. The names of the fields are those of the attributes in the file. The names of the types are inferred from
 * the game's own texts "WoldInfo(stage)", "WorldInfo(area)" and "void WorldInfoParser::retrieveWorldElement(const XML_Char**)".
 */

#include "game/types.h"

typedef struct StageInfo StageInfo;
typedef struct AreaInfo AreaInfo;

/* An element "stage" of the file. */
struct StageInfo {
    SimdOctaword name;      /* 0x00 */
    AreaInfo *areas;        /* 0x20: the first area, where the stage begins; the others follow it */
    s32 areaCount;          /* 0x24 */
    s32 norma;              /* 0x28: monkeys to catch while this is the stage up to which the player has come ("stage_progress");
                             * in earlier stages all monkeys are to be caught (stage_countMonkeysToCatch) */
    s32 trialNorma;         /* 0x2C: monkeys to catch in the time attack */
    s32 trialGold;          /* 0x30: the longest times for the three medals of the time attack, in hundredths of a second
                             * (timeAttack_getMedal) */
    s32 trialSilver;        /* 0x34 */
    s32 trialBronze;        /* 0x38 */
    char *note;             /* 0x3C: a remark; nothing is known to read it */
};

/* An element "area" of the file. */
struct AreaInfo {
    SimdOctaword name;      /* 0x00 */
    SimdOctaword bgm;       /* 0x20: background music */
    SimdOctaword se;        /* 0x40: sound effects */
    b8 frameskip;           /* 0x60: "t..." (true) in the file */
    char *note;             /* 0x64 */
    StageInfo *stage;       /* 0x68: the stage to which it belongs */
};

#ifdef __cplusplus
extern "C" {
#endif

/* The list of the stages for quick access: filled by worldInfo_load. */
extern StageInfo *worldInfo_stages;
extern s32 worldInfo_stageCount;

void worldInfo_load(void);      /* when the game starts, or loads its data anew */
void worldInfo_unload(void);    /* when the game ends, and before the data is loaded anew */

StageInfo *findStage(const SimdOctaword *stageName);            /* 0: there is no such stage */
AreaInfo *findArea(const SimdOctaword *areaName);               /* 0: there is no such area */
s32 findStageNumber(const SimdOctaword *stageName);             /* place in the list from 0 on; -1: there is no such stage */
StageInfo *findNextStage(const SimdOctaword *stageName);        /* 0 behind the last stage */
AreaInfo *findFirstAreaOfStage(const SimdOctaword *areaName);   /* where the stage begins that contains this area */
b8 isBossStage(const StageInfo *stage);

/* What the tutorial in an area is about: the number of a gadget (areas "tg_...") or a costume (areas "tb_..."); 0 in other areas. */
s32 AreaInfo_getTutorialGadget(const AreaInfo *area);
s32 AreaInfo_getTutorialCostume(const AreaInfo *area);

#ifdef __cplusplus
}

#include "game/name32_map.h"
#include "game/xml_reader.h"

template <>
NameMapOf<AreaInfo>::~NameMapOf();      /* the only destructor of such a map that is not inline */

/* The lists of the file, in its order. There is one, which world_info.cpp makes when it is used first. */
struct WorldInfo {
    StageInfo *stages;              /* 0x00 */
    s32 stageCount;                 /* 0x04 */
    AreaInfo *areas;                /* 0x08: the areas of all stages, one stage after the other */
    s32 areaCount;                  /* 0x0C */
    NameMapOf<StageInfo> stagesByName; /* 0x10 */
    NameMapOf<AreaInfo> areasByName;  /* 0x14 */

    WorldInfo() : stages(0), areas(0) {}
    void clear();
};

/* Reads worldinfo3 into the lists. An element "world" with the numbers of stages and areas contains the elements "stage", and
 * each of these its elements "area". */
struct WorldInfoParser : XmlReader {
    StageInfo *stage;       /* 0x08: the entry that is filled next */
    AreaInfo *area;         /* 0x0C */

    virtual ~WorldInfoParser() {}
    virtual void startElement(const char *name, const char **attributes);
    virtual void endElement(const char *name);
    void retrieveWorldElement(const char **attributes);
    void retrieveStageElement(const char **attributes);
    void retrieveAreaElement(const char **attributes);
};
#endif

#endif
