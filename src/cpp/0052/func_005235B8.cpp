// Reads an element "area" of the file worldinfo3 (a member function of WorldInfoParser whose name is unknown).
#include "world_info.h"

extern "C" {
extern const char D_006EF778[]; /* "name" */
extern const char D_006EF7C8[]; /* "note" */
extern const char D_006EF7D8[]; /* "bgm" */
extern const char D_006EF7E0[]; /* "se" */
extern const char D_006EF7E8[]; /* "frameskip" */
s32 strcmp(const char *, const char *);
u32 strlen(const char *);
char *strcpy(char *, const char *);
WorldName Octaword_fromText(const char *);
void func_0036D610(void **map, const WorldName *key, void *value); /* adds an entry */
}

extern "C" void func_005235B8(WorldInfoParser *self, const char **attributes)
{
    WorldInfo *world = worldInfo();
    for (; *attributes; attributes += 2) {
        if (strcmp(attributes[0], D_006EF778) == 0) {
            self->area->name = Octaword_fromText(attributes[1]);
        } else if (strcmp(attributes[0], D_006EF7D8) == 0) {
            self->area->bgm = Octaword_fromText(attributes[1]);
        } else if (strcmp(attributes[0], D_006EF7E0) == 0) {
            self->area->se = Octaword_fromText(attributes[1]);
        } else if (strcmp(attributes[0], D_006EF7E8) == 0) {
            self->area->frameskip = attributes[1][0] == 't';
        } else if (strcmp(attributes[0], D_006EF7C8) == 0) {
            self->area->note = new char[strlen(attributes[1]) + 1];
            strcpy(self->area->note, attributes[1]);
        }
    }
    AreaInfo *entry = self->area;
    entry->stage = self->stage;
    self->stage->areaCount++;
    func_0036D610(&world->areasByName, &entry->name, entry);
}
