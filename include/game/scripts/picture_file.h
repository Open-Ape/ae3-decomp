#ifndef GAME_SCRIPTS_PICTURE_FILE_H
#define GAME_SCRIPTS_PICTURE_FILE_H

/* Files of pictures (*.pck) as StationComment uses them. */
#include "game/types.h"

struct PictureFile {
    void *parts[4];

    PictureFile(void *data);
    ~PictureFile() throw();
};

/* One picture of a file. */
struct PictureEntry {
    const char *name;
    s32 size;
    void *data;
};

/* A list of them. */
struct PictureEntries {
    void *parts[4];

    PictureEntries();
    ~PictureEntries() throw();
};

/* A part of a PictureList with its animation. */
struct PicturePart {
    u8 pad00[0x25];
    bool playing;               /* 0x25 */
    u8 pad26[6];
    f32 start, end;             /* 0x2C: frames of the animation */
    u8 pad34[8];
    bool inFront;               /* 0x3C */
    u8 pad3D[0x4B];
    f32 **animation;            /* 0x88: its number 2 is how many frames there are */
};

extern "C" {
void *fileReader();                                  /* the files that are loaded */
s32 FileReader_getDefaultAllocator(void *files);
void *FileReader_load(void *files, const char *path, s32 arg2, s32 arg3);
void PackageReader_addResources(PictureFile *file);
void PackageReader_getSection(PictureFile *file, const char *kind, PictureEntries *entries);
s32 PackageSection_getCount(PictureEntries *entries);             /* how many there are */
PictureEntry *PackageSection_getEntry(PictureEntries *entries, s32 number);
void FileReader_free(void *files, const char *path);
void PackageReader_removeResources(PictureFile *file);
void spriteLayers_delete(s32 layer);
}

#endif
