// WorldInfoParser::retrieveWorldElement(const XML_Char**) (name from the game's own debug text at 0x006EF6F8): reads
// the element "world" of the file worldinfo3, which gives the numbers of stages and areas, and makes room for them.
#include "world_info.h"

extern "C" {
extern const char D_006EF6F8[]; /* "void WorldInfoParser::retrieveWorldElement(const XML_Char**)" */
extern const char D_006EF738[]; /* "stage_num" */
extern const char D_006EF748[]; /* "area_num" */
extern const char D_006EF758[]; /* "WoldInfo(stage)" */
extern const char D_006EF768[]; /* "WorldInfo(area)" */
s32 strcmp(const char *, const char *);
s32 atoi(const char *);
void *func_0036EDAC(u32 size, const char *name, const char *function);
}

void WorldInfoParser::retrieveWorldElement(const char **attributes)
{
    WorldInfo *world = worldInfo();
    for (; *attributes; attributes += 2) {
        if (strcmp(attributes[0], D_006EF738) == 0) {
            world->stageCount = atoi(attributes[1]);
            stage = world->stages = (StageInfo *)func_0036EDAC(world->stageCount * sizeof(StageInfo), D_006EF758,
                                                               D_006EF6F8);
        } else if (strcmp(attributes[0], D_006EF748) == 0) {
            world->areaCount = atoi(attributes[1]);
            area = world->areas = (AreaInfo *)func_0036EDAC(world->areaCount * sizeof(AreaInfo), D_006EF768,
                                                            D_006EF6F8);
        }
    }
}
