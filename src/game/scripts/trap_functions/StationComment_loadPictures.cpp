/* Loads the pictures of the window for Akie's texts. It stands beside trap_functions.cpp because the joined file does not give
 * its order of instructions yet. */
#include "game/scripts/travel_station.h"
#include "game/scripts/picture_file.h"

extern "C" {
void spriteLayers_create(s32 layer, s32 pictures, s32 parts);
void LayoutSet_add(PictureList *pictures, const simd::Octaword &name, void *part, s32 layer);
PicturePart *LayoutSet_find(PictureList *pictures, const simd::Octaword &name);
void Octaword_fromText(simd::Octaword *name, const char *text);
s32 strcmp(const char *a, const char *b);
s32 strncmp(const char *a, const char *b, u32 size);
}

void StationComment::loadPictures()
{
    s32 i = 0;
    spriteLayers_create(0x19, 0x10, 0x20);
    void *files = fileReader();
    PictureFile file(FileReader_load(files, "/etc/travel/ui_travel.pck.sz", FileReader_getDefaultAllocator(files), 0));
    simd::Octaword name;
    PictureEntries entries;
    PackageReader_addResources(&file);
    PackageReader_getSection(&file, "uis", &entries);
    for (; i < PackageSection_getCount(&entries); i++) {
        if (strcmp(PackageSection_getEntry(&entries, i)->name, "ui_mecha_info") != 0 &&
            strncmp(PackageSection_getEntry(&entries, i)->name, "ui_training", 11) != 0) {
            Octaword_fromText(&name, PackageSection_getEntry(&entries, i)->name);
            LayoutSet_add(&pictures, name, PackageSection_getEntry(&entries, i)->data, 0x19);
            PicturePart *part = LayoutSet_find(&pictures, name);
            part->end = (*part->animation)[2] - 1.0f;
            part->start = 1.0f;
            part->playing = true;
            if (strcmp(PackageSection_getEntry(&entries, i)->name, "ui_tel_talkwindow") == 0)
                part->inFront = true;
        }
    }
}
