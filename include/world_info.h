#ifndef WORLD_INFO_H
#define WORLD_INFO_H

/* The stages of the game and their areas, read from the file worldinfo3 at the start (func_00290C64). For C and C++.

   The names of the members are those of the attributes in that file. The names of the types are inferred from the
   game's own debug texts "WoldInfo(stage)", "WorldInfo(area)" and
   "void WorldInfoParser::retrieveWorldElement(const XML_Char**)". */

#include "common.h"

typedef struct WorldName {
    u128 lo, hi;
} WorldName;

typedef struct StageInfo StageInfo;
typedef struct AreaInfo AreaInfo;

struct StageInfo {
    WorldName name;
    AreaInfo *areas; /* the first one; the others follow it */
    s32 areaCount;
    s32 norma, trialNorma; /* the number of monkeys to catch */
    s32 trialGold, trialSilver, trialBronze; /* times in hundredths of a second */
    char *note;
};

struct AreaInfo {
    WorldName name, bgm, se;
    u8 frameskip;
    char *note;
    StageInfo *stage;
};

typedef struct WorldInfo {
    StageInfo *stages;
    s32 stageCount;
    AreaInfo *areas;
    s32 areaCount;
    void *stagesByName, *areasByName; /* maps */
} WorldInfo;

#ifdef __cplusplus
extern "C" {
#define WORLD_INFO_NOTHROW throw()
#else
#define WORLD_INFO_NOTHROW
#endif
extern s8 D_0072D4B8;
extern WorldInfo D_00772748;
s32 func_00523008(void **map) WORLD_INFO_NOTHROW; /* sets up the map of the stages */
s32 func_0052301C(void **map) WORLD_INFO_NOTHROW; /* sets up the map of the areas */
void func_00291148(void) WORLD_INFO_NOTHROW;      /* deletes both maps */
s32 atexit(void (*)(void)) WORLD_INFO_NOTHROW;
#ifdef __cplusplus
}
#endif

/* The only instance; the first call sets it up. */
static inline WorldInfo *worldInfo(void)
{
    if (!D_0072D4B8) {
        D_00772748.areas = 0;
        D_00772748.stages = 0;
        func_00523008(&D_00772748.stagesByName);
        func_0052301C(&D_00772748.areasByName);
        /* matching device: publish the guard before registering cleanup. */
        *(volatile s8 *)&D_0072D4B8 = 1;
        atexit(func_00291148);
    }
    return &D_00772748;
}

#ifdef __cplusplus

/* The virtual tables of these classes are in the game's data, not in the sources. */
#pragma interface

/* Reads an XML file (placeholder name: the address of its destructor). */
struct B_0036C308 {
    void *expat;

    B_0036C308() throw();
    virtual ~B_0036C308() throw();
    virtual void startElement(const char *name, const char **attributes);
    virtual void endElement(const char *name);
};

struct WorldInfoParser : B_0036C308 {
    StageInfo *stage; /* the ones that are read */
    AreaInfo *area;

    WorldInfoParser() throw() {}
    virtual ~WorldInfoParser() throw() {}
    virtual void startElement(const char *name, const char **attributes);
    virtual void endElement(const char *name);
    void retrieveWorldElement(const char **attributes);
};

#endif

#endif
