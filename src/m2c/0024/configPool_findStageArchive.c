#include "common.h"
#include "name_compare.h"

struct Vec;
struct BdIter { struct Vec *p; };

extern void FileList_construct(struct BdIter *);
extern void FileList_destruct(struct BdIter *);
extern s32 FileList_findData(struct BdIter *, const char *);
extern s32 FileReader_listDirectory(void **, void *, const char *, const char *);
extern void **fileReader(void);
extern s32 snprintf(char *, u32, const char *, ...);
extern const char D_006EA730[], D_006EA740[], D_006EA748[];

/* Finds the archive exdb.pck with the settings tables of a stage in the folder of that stage; 0 if the name is empty
 * or there is none. */
s32 configPool_findStageArchive(const char *stage)
{
    char path[0x80];
    /* matching device: reserve the full 16-byte iterator slot. Only the first pointer is used. */
    struct BdIter it[4];
    s32 empty = 0;
    s32 result;

    /* matching device: preserve both uses of stage while preparing the path buffer. */
    register const s128 *name asm("t6") = (const s128 *)stage;
    register const char *text asm("a3");
    register char *buffer asm("a0");

    /* matching device: keep the aligned name loads separate from the string argument. */
    __asm__("" : "+r"(name));
    text = stage;
    buffer = path;
    /* matching device: prepare the string argument before the empty-name check. */
    __asm__("" : "+r"(text));
    if (emptyName(name[0]))
        empty = emptyName(name[1]) != 0;

    result = 0;
    if (!(u8)empty) {
        void **manager;
        s32 found;

        snprintf(buffer, sizeof(path), D_006EA730, text);
        manager = fileReader();
        FileList_construct(it);
        FileReader_listDirectory(manager, it, path, D_006EA740);
        found = FileList_findData(it, D_006EA748);
        FileList_destruct(it);
        result = found;
    }
    return result;
}
