// Reads an element "stage" of the file worldinfo3 (a member function of WorldInfoParser whose name is unknown). The
// elements "area" that follow it belong to this stage.
#include "world_info.h"

extern "C" {
extern const char D_006EF778[]; /* "name" */
extern const char D_006EF780[]; /* "norma" */
extern const char D_006EF788[]; /* "trial_norma" */
extern const char D_006EF798[]; /* "trial_gold" */
extern const char D_006EF7A8[]; /* "trial_silver" */
extern const char D_006EF7B8[]; /* "trial_bronze" */
extern const char D_006EF7C8[]; /* "note" */
s32 atoi(const char *);
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
u32 strlen(const char *);
char *strcpy(char *, const char *);
WorldName Octaword_fromText(const char *);
void func_0036D610(void **map, const WorldName *key, void *value); /* adds an entry */
}

extern "C" void func_00523374(WorldInfoParser *self, const char **attributes)
{
    WorldInfo *world = worldInfo();
    for (; *attributes; attributes += 2) {
        if (strcmp(attributes[0], D_006EF778) == 0) {
            self->stage->name = Octaword_fromText(attributes[1]);
        } else if (strcmp(attributes[0], D_006EF780) == 0) {
            self->stage->norma = atoi(attributes[1]);
        } else if (strcmp(attributes[0], D_006EF788) == 0) {
            self->stage->trialNorma = atoi(attributes[1]);
        } else if (strcmp(attributes[0], D_006EF798) == 0) {
            self->stage->trialGold = (s32)(atoff(attributes[1]) * 100.0f);
        } else if (strcmp(attributes[0], D_006EF7A8) == 0) {
            self->stage->trialSilver = (s32)(atoff(attributes[1]) * 100.0f);
        } else if (strcmp(attributes[0], D_006EF7B8) == 0) {
            self->stage->trialBronze = (s32)(atoff(attributes[1]) * 100.0f);
        } else if (strcmp(attributes[0], D_006EF7C8) == 0) {
            self->stage->note = new char[strlen(attributes[1]) + 1];
            strcpy(self->stage->note, attributes[1]);
        }
    }
    StageInfo *entry = self->stage;
    entry->areas = self->area;
    entry->areaCount = 0;
    func_0036D610(&world->stagesByName, &entry->name, entry);
}
