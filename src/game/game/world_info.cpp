/*
 * The list of all stages and areas of the game, read from the file worldinfo3 (folder "/startup"), and the questions the game
 * asks about it: which stage has this name, to which stage does this area belong, which stage comes next.
 */
#include "game/game/world_info.h"
#include "name_compare.h"

/* The name of a practice area and what is practised there. */
struct TrainingArea {
    const char *area;
    s32 number;
};

/* The numbers are those of the player: 1 club, 2 net, 3 radar, 4 hoop, 5 slingshot, 6 RC Car, 7 flyer. */
static const TrainingArea trainingGadgets[] = {
    { "tg_ami", 2 },
    { "tg_bou", 1 },
    { "tg_rad", 3 },
    { "tg_dsh", 4 },
    { "tg_oyo", 2 },
    { "tg_pac", 5 },
    { "tg_yon", 6 },
    { "tg_ton", 7 },
    { 0, 0 }
};

/* 1 knight, 2 cowboy, 3 ninja, 4 magician, 5 kung-fu fighter, 6 hero, 7 monkey. */
static const TrainingArea trainingCostumes[] = {
    { "tb_kni", 1 },
    { "tb_cow", 2 },
    { "tb_nin", 3 },
    { "tb_ara", 4 },
    { "tb_kun", 5 },
    { "tb_hro", 6 },
    { "tb_saru", 7 },
    { 0, 0 }
};

struct FileChunks;

inline void *operator new(u32, void *place) { return place; }

extern "C" {
extern WorldInfo worldInfo_instance;
extern s8 worldInfo_isConstructed;
extern const simd::Octaword stageName_boss;             /* "boss" */
extern const simd::Octaword stageName_specter;          /* "specter" */

s32 atexit(void (*function)());
s32 atoi(const char *);
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
u32 strlen(const char *);
char *strcpy(char *, const char *);
simd::Octaword Octaword_fromText(const char *text);
s32 simd_matchesPattern(u128 letters, u128 pattern);          /* the same as matchesPattern below for 16 letters */

/* memory with a name for the debug menu, and its release */
void *MemoryManager_allocate(u32 size, const char *name, const char *function);
void MemoryManager_free(void *memory);

/* files that were loaded in one piece */
void *fileReader();                                  /* the owner of the files */
s32 FileReader_listDirectory(void *files, FileChunks *result, const char *folder, const char *kind);   /* loads a folder */
void FileList_construct(FileChunks *self);                   /* constructor */
void FileList_destruct(FileChunks *self);                   /* destructor */
const char *FileList_findData(FileChunks *self, const char *name);      /* contents of a file */
s32 FileList_findSize(FileChunks *self, const char *name);  /* its size */

void worldInfo_destructAtExit();
}

/* A folder of files in memory. */
struct FileChunks {
    u128 unknown_00;

    FileChunks() { FileList_construct(this); }
    ~FileChunks() { FileList_destruct(this); }
};

/* The only WorldInfo. The first call constructs it. In the original this was surely a static variable of a function, for which the
 * compiler makes the same code; it is written out here so that the flag and the function for atexit have names. */
static inline WorldInfo *worldInfo()
{
    if (!worldInfo_isConstructed) {
        new (&worldInfo_instance) WorldInfo;
        /* matching device: volatile stores the flag before the call of atexit. */
        *(volatile s8 *)&worldInfo_isConstructed = 1;
        atexit(worldInfo_destructAtExit);
    }
    return &worldInfo_instance;
}

static inline bool isNamed(const AreaInfo *area, const simd::Octaword &name)
{
    return sameName(area->name.lo, name.lo) && sameName(area->name.hi, name.hi);
}

/* The number that a table gives for the name of an area, or 0. */
static inline s32 findTraining(const AreaInfo *area, const TrainingArea *entry)
{
    for (; entry->area; entry++) {
        if (isNamed(area, Octaword_fromText(entry->area)))
            return entry->number;
    }
    return 0;
}

/* The first 16 letters of matchesPattern. */
static inline s32 lettersMatch(u128 letters, u128 pattern)
{
    /* matching device: the mask stays in t6. It has ones for each letter that the pattern gives. */
    register u128 given asm("t6");
    asm("pceqb %0,%1,$0" : "=r"(given) : "r"(pattern));
    asm("pceqb %0,%1,$0" : "=r"(given) : "r"(given));
    letters = (u128)__builtin_mips5900_pand((m2c_ee_v2di)letters, (m2c_ee_v2di)given);
    /* matching device: sameName(letters, pattern) in two statements, between which the compiler moves nothing. */
    u128 equal;
    asm("pceqw %0,%1,%2" : "=r"(equal) : "r"(letters), "r"(pattern));
    s32 same;
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(equal));
    return same;
}

/* Whether a name has the letters of a pattern. A 0 in the pattern stands for any letter; as a short text is filled up with
 * zeros, "boss" matches all names that begin with it. */
static inline bool matchesPattern(const simd::Octaword &name, const simd::Octaword &pattern)
{
    return lettersMatch(name.lo, pattern.lo) && simd_matchesPattern(name.hi, pattern.hi);
}

extern "C" {

/* The gadget that is practised in this area; 0 if it is none of the areas "tg_...". */
s32 AreaInfo_getTutorialGadget(const AreaInfo *area)
{
    return findTraining(area, trainingGadgets);
}

/* The costume that is practised in this area; 0 if it is none of the areas "tb_...". */
s32 AreaInfo_getTutorialCostume(const AreaInfo *area)
{
    return findTraining(area, trainingCostumes);
}

/* Reads the lists from the file worldinfo3. Called when the game starts, and after worldInfo_unload when the main loop loads all
 * data anew (game_restart). */
void worldInfo_load()
{
    void *files = fileReader();
    FileChunks startup;
    FileReader_listDirectory(files, &startup, "/startup", "xml");
    const char *text = FileList_findData(&startup, "worldinfo3");
    {
        WorldInfoParser parser;
        parser.parse(text, FileList_findSize(&startup, "worldinfo3"), true);
    }
    worldInfo_stages = worldInfo()->stages;
    worldInfo_stageCount = worldInfo()->stageCount;
}

/* Frees the lists. Called when the game ends and before all data is loaded anew; worldInfo_stageCount keeps its value. */
void worldInfo_unload()
{
    worldInfo()->clear();
    worldInfo_stages = 0;
}

StageInfo *findStage(const simd::Octaword *stageName)
{
    StageInfo *stage = worldInfo()->stagesByName.find(*stageName);
    return stage;
}

s32 findStageNumber(const simd::Octaword *stageName)
{
    StageInfo *stage = worldInfo()->stagesByName.find(*stageName);
    if (stage)
        return stage - worldInfo_stages;
    return -1;
}

AreaInfo *findArea(const simd::Octaword *areaName)
{
    AreaInfo *area = worldInfo()->areasByName.find(*areaName);
    return area;
}

/* The first area of the stage to which the given area belongs: the stage begins again there. The area must exist. */
AreaInfo *findFirstAreaOfStage(const simd::Octaword *areaName)
{
    return findArea(areaName)->stage->areas;
}

/* The stage behind this one in the list, 0 for the last one. For an unknown name it is the first stage. */
StageInfo *findNextStage(const simd::Octaword *stageName)
{
    s32 number = findStageNumber(stageName);
    s32 nextNumber = number + 1;
    StageInfo *next = 0;
    if (number != worldInfo_stageCount - 1)
        next = &worldInfo_stages[nextNumber];
    return next;
}

/* Whether the name of the stage begins with "boss" or "specter". */
b8 isBossStage(const StageInfo *stage)
{
    simd::Octaword boss, specter;
    return matchesPattern(stage->name, boss = stageName_boss) || matchesPattern(stage->name, specter = stageName_specter);
}

/* Runs when the program ends (atexit). */
void worldInfo_destructAtExit()
{
    worldInfo_instance.~WorldInfo();
}

}

/* Frees both lists and empties both maps. The notes of the stages and areas are not freed. */
void WorldInfo::clear()
{
    if (stages) {
        MemoryManager_free(stages);
        stages = 0;
    }
    if (areas) {
        MemoryManager_free(areas);
        areas = 0;
    }
    stagesByName.clear();
    areasByName.clear();
}

/* The begin of an element of the file; others than these three are ignored. */
void WorldInfoParser::startElement(const char *name, const char **attributes)
{
    if (strcmp(name, "world") == 0)
        retrieveWorldElement(attributes);
    else if (strcmp(name, "stage") == 0)
        retrieveStageElement(attributes);
    else if (strcmp(name, "area") == 0)
        retrieveAreaElement(attributes);
}

/* The end of a stage or an area: go on to the next entry of its list. */
void WorldInfoParser::endElement(const char *name)
{
    if (strcmp(name, "stage") == 0)
        stage++;
    else if (strcmp(name, "area") == 0)
        area++;
}

template <>
NameMapOf<AreaInfo>::~NameMapOf()
{
}

/* The element "world" around all others gives the numbers of stages and areas: makes room for them. */
void WorldInfoParser::retrieveWorldElement(const char **attributes)
{
    WorldInfo *world = worldInfo();
    for (; *attributes; attributes += 2) {
        if (strcmp(attributes[0], "stage_num") == 0) {
            world->stageCount = atoi(attributes[1]);
            stage = world->stages = (StageInfo *)MemoryManager_allocate(
                world->stageCount * sizeof(StageInfo), "WoldInfo(stage)",
                "void WorldInfoParser::retrieveWorldElement(const XML_Char**)");
        } else if (strcmp(attributes[0], "area_num") == 0) {
            world->areaCount = atoi(attributes[1]);
            area = world->areas = (AreaInfo *)MemoryManager_allocate(
                world->areaCount * sizeof(AreaInfo), "WorldInfo(area)",
                "void WorldInfoParser::retrieveWorldElement(const XML_Char**)");
        }
    }
}

/* An element "stage". The elements "area" that follow it until its end belong to it. */
void WorldInfoParser::retrieveStageElement(const char **attributes)
{
    WorldInfo *world = worldInfo();
    for (; *attributes; attributes += 2) {
        if (strcmp(attributes[0], "name") == 0) {
            stage->name = Octaword_fromText(attributes[1]);
        } else if (strcmp(attributes[0], "norma") == 0) {
            stage->norma = atoi(attributes[1]);
        } else if (strcmp(attributes[0], "trial_norma") == 0) {
            stage->trialNorma = atoi(attributes[1]);
        } else if (strcmp(attributes[0], "trial_gold") == 0) {
            stage->trialGold = (s32)(atoff(attributes[1]) * 100.0f);
        } else if (strcmp(attributes[0], "trial_silver") == 0) {
            stage->trialSilver = (s32)(atoff(attributes[1]) * 100.0f);
        } else if (strcmp(attributes[0], "trial_bronze") == 0) {
            stage->trialBronze = (s32)(atoff(attributes[1]) * 100.0f);
        } else if (strcmp(attributes[0], "note") == 0) {
            stage->note = new char[strlen(attributes[1]) + 1];
            strcpy(stage->note, attributes[1]);
        }
    }
    StageInfo *entry = stage;
    entry->areas = area;
    entry->areaCount = 0;
    world->stagesByName.add(entry->name, entry);
}

/* An element "area". */
void WorldInfoParser::retrieveAreaElement(const char **attributes)
{
    WorldInfo *world = worldInfo();
    for (; *attributes; attributes += 2) {
        if (strcmp(attributes[0], "name") == 0) {
            area->name = Octaword_fromText(attributes[1]);
        } else if (strcmp(attributes[0], "bgm") == 0) {
            area->bgm = Octaword_fromText(attributes[1]);
        } else if (strcmp(attributes[0], "se") == 0) {
            area->se = Octaword_fromText(attributes[1]);
        } else if (strcmp(attributes[0], "frameskip") == 0) {
            area->frameskip = attributes[1][0] == 't';
        } else if (strcmp(attributes[0], "note") == 0) {
            area->note = new char[strlen(attributes[1]) + 1];
            strcpy(area->note, attributes[1]);
        }
    }
    AreaInfo *entry = area;
    entry->stage = stage;
    stage->areaCount++;
    world->areasByName.add(entry->name, entry);
}
