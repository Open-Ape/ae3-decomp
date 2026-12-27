#include "common.h"

/* Handle layouts follow the constructors and the 16-byte table stride. */
struct File { void *entries; u8 pad[12]; };
struct Reader { void *table; u8 pad[12]; };
struct List { void *items; s32 index; u8 pad[8]; };
struct Entry { const char *name; s32 field4; s32 value; s32 fieldC; };

extern "C" {
void FileList_construct(File *);
void FileList_destruct(File *);
void **fileReader();
s32 FileReader_listDirectory(void **, File *, const char *, const char *);
s32 FileList_findData(File *, const char *);
void PackageReader_construct(Reader *, s32);
void PackageSection_construct(List *);
void PackageReader_getSection(Reader *, const char *, List *);
s32 PackageSection_getCount(List *);
Entry *PackageSection_getEntry(List *, s32);
void PackageSection_destruct(List *);
void PackageReader_destruct(Reader *);
s32 strcmp(const char *, const char *);
}

static inline bool done(const List &list, s32 count) { return list.index >= count; }

struct Picture { u8 data[0x18]; };
extern "C" {
s32 FileList_atEnd(File *);
const char *FileList_getName(File *);
void FileList_next(File *);
s32 FileList_getData(File *);
const char *stageFiles_getDirectory();
void _ZN8Ipicture10initializeEii(Picture *, s32, s32);
void PictureShow_startNextDecode();
extern Picture D_0063F1B0[2];
extern s32 D_0063F1E0, D_0063F1E4, D_0063F1F0[10];
extern f32 D_0063F1E8;
extern const char D_006D0A80[], D_006D0A88[], D_006D0A98[];
}

/* Finds up to ten compressed pictures in the package character of the stage, makes two buffers of 512 by 448 and
 * starts decoding the first two. */
extern "C" void PictureShow_initialize()
{
    Reader reader;
    List list;
    File file;
    FileList_construct(&file);
    void **mgr = fileReader();
    FileReader_listDirectory(mgr, &file, stageFiles_getDirectory(), D_006D0A80);
    for (; !FileList_atEnd(&file); FileList_next(&file)) {
        if (strcmp(D_006D0A88, FileList_getName(&file)) == 0) {
            PackageReader_construct(&reader, FileList_getData(&file));
            PackageSection_construct(&list);
            list.index = 0;
            PackageReader_getSection(&reader, D_006D0A98, &list);
            for (s32 i = 0; i < 10 && !done(list, PackageSection_getCount(&list)); i++) {
                D_0063F1F0[i] = PackageSection_getEntry(&list, list.index)->value;
                list.index++;
            }
            PackageSection_destruct(&list);
            PackageReader_destruct(&reader);
            break;
        }
    }
    for (s32 i = 0; i < 2; i++)
        _ZN8Ipicture10initializeEii(&D_0063F1B0[i], 512, 448);
    D_0063F1E0 = D_0063F1E4 = 0;
    PictureShow_startNextDecode();
    D_0063F1E0 ^= 1;
    PictureShow_startNextDecode();
    D_0063F1E0 ^= 1;
    D_0063F1E8 = 1.0f;
    FileList_destruct(&file);
}
