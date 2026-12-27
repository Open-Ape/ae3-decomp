#include "common.h"
extern "C" int strcmp(const char *, const char *);

struct File { u8 pad[16]; };
struct Reader { u8 pad[16]; };
struct List { s32 pad; s32 index; s32 rest[2]; };
struct Entry { char *name; s32 pad; s32 value; };

extern "C" {
void FileList_construct(File *);
void FileList_destruct(File *);
void **fileReader(void);
s32 FileReader_listDirectory(void **, File *, const char *, const char *);
s32 FileList_findData(File *, const char *);
void PackageReader_construct(Reader *, s32);
void PackageSection_construct(List *);
void PackageReader_getSection(Reader *, const char *, List *);
s32 PackageSection_getCount(List *);
s32 PackageSection_getEntry(List *, s32);
void PackageSection_destruct(List *);
void PackageReader_destruct(Reader *);
extern char D_0071E208[], D_0071E210[];
}

static inline bool Done(const List &list, s32 n) { return list.index >= n; }

extern "C" s32 LayoutFinder_find(void *self, const char *name, const char *path, const char *key)
{
    Reader reader;
    List list;
    File file;
    s32 result = 0;
    FileList_construct(&file);
    FileReader_listDirectory(fileReader(), &file, path, D_0071E208);
    /* matching device: preserve argument preparation order. */
    register File *source asm("a0") = &file;
    const char *field = key;
    __asm__("" : "+r"(source));
    PackageReader_construct(&reader, FileList_findData(source, field));
    const char *section = D_0071E210;
    PackageSection_construct(&list);
    list.index = 0;
    PackageReader_getSection(&reader, section, &list);
    for (; !Done(list, PackageSection_getCount(&list)); list.index++) {
        Entry *p = (Entry *)PackageSection_getEntry(&list, list.index);
        if (strcmp(name, p->name) == 0) {
            result = ((Entry *)PackageSection_getEntry(&list, list.index))->value;
            break;
        }
    }
    PackageSection_destruct(&list);
    PackageReader_destruct(&reader);
    FileList_destruct(&file);
    return result;
}
