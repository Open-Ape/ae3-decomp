#include "common.h"

struct Entry {
    const char *key;
    s32 kind;
    s32 value;
    s32 extra;
};
struct Reader { s32 w[4]; };
struct List;
struct BdIter;

extern "C" {
extern char D_0071ECB8[], D_0071ECC0[], D_0071ECD0[];
extern char D_0071ECD8[], D_0071ECF0[], D_0071ED08[], D_0071ED18[];
extern char D_0071ED28[], D_0071ED38[], D_0071ED48[], D_0071ED58[];
void FileList_construct(BdIter *) throw();
void FileList_destruct(BdIter *) throw();
void **fileReader() throw();
void *stageFiles_getDirectory() throw();
s32 FileReader_listDirectory(s32 *, BdIter *, void *, const char *) throw();
s32 FileList_findData(BdIter *, const char *) throw();
void PackageReader_construct(Reader *, s32 *) throw();
void PackageSection_construct(List *) throw();
void PackageReader_getSection(Reader *, const char *, List *) throw();
s32 PackageSection_getCount(List *) throw();
s32 PackageSection_getEntry(List *, s32) throw();
void PackageSection_destruct(List *) throw();
void PackageReader_destruct(Reader *) throw();
s32 **RobotDisplay_get(s32) throw();
void RobotDisplay_load(s32 **, s32, s32, s32, s32, s32, s32, s32, s32) throw();
s32 strcmp(const char *, const char *) throw();
}

struct Vec;
struct BdIter {
    Vec *p;
    BdIter() { FileList_construct(this); }
    ~BdIter() { FileList_destruct(this); }
};
struct List {
    void *p;
    List() { PackageSection_construct(this); }
    ~List() { PackageSection_destruct(this); }
};

struct RobotHud {
    void *owner;
    bool active;
    f32 speed;
    s32 padC;
    bool visible;
    u8 pad11[0x33];
    f32 limit;
    u8 pad48[8];

    RobotHud(void *);
};

RobotHud::RobotHud(void *parent)
    : owner(parent), active(false), speed(2.0f), visible(false)
{
    s32 a = 0, b = 0, c = 0, d = 0, e = 0, f = 0, g = 0, h = 0;
    Reader reader;
    BdIter stream;
    BdIter *it = &stream;
    FileReader_listDirectory((s32 *)fileReader(), it, stageFiles_getDirectory(), D_0071ECB8);
    s32 *data = (s32 *)FileList_findData(it, D_0071ECC0);
    if (data) {
        PackageReader_construct(&reader, data);
        {
            List entries;
            List *list = &entries;
            PackageReader_getSection(&reader, D_0071ECD0, list);
            for (s32 i = 0; i < PackageSection_getCount(list); ++i) {
                const char *key = ((Entry *)PackageSection_getEntry(list, i))->key;
                if (strcmp(key, D_0071ECD8) == 0)
                    a = ((Entry *)PackageSection_getEntry(list, i))->value;
                else if (strcmp(key, D_0071ECF0) == 0)
                    b = ((Entry *)PackageSection_getEntry(list, i))->value;
                else if (strcmp(key, D_0071ED08) == 0)
                    c = ((Entry *)PackageSection_getEntry(list, i))->value;
                else if (strcmp(key, D_0071ED18) == 0)
                    d = ((Entry *)PackageSection_getEntry(list, i))->value;
                else if (strcmp(key, D_0071ED28) == 0)
                    e = ((Entry *)PackageSection_getEntry(list, i))->value;
                else if (strcmp(key, D_0071ED38) == 0)
                    f = ((Entry *)PackageSection_getEntry(list, i))->value;
                else if (strcmp(key, D_0071ED48) == 0)
                    h = ((Entry *)PackageSection_getEntry(list, i))->value;
                else if (strcmp(key, D_0071ED58) == 0)
                    g = ((Entry *)PackageSection_getEntry(list, i))->value;
            }
        }
        PackageReader_destruct(&reader);
    }
    RobotDisplay_load(RobotDisplay_get(0), a, b, c, d, e, f, g, h);
    limit = 4000.0f;
}

