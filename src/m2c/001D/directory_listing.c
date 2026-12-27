#include "common.h"

typedef struct DirectoryEntry {
    s32 mode;
    u8 pad04[0x3C];
} DirectoryEntry;

s32 vfi_openDirectory(void *archive, const char *path);
s32 vfi_countDirectories(void *archive, s32 directory);
s32 vfi_countFiles(void *archive, s32 directory);
s32 vfi_nextDirectory(void *archive, s32 directory, s32 previous);
s32 vfi_nextFile(void *archive, s32 directory, s32 previous);
char *vfi_getDirectoryName(void *archive, s32 directory);
char *vfi_getFileName(void *archive, s32 file);
void *memset(void *, s32, u32);
char *strcpy(char *, const char *);
u32 strlen(const char *);

/* Lists the folders, then the files in a folder of the archive, names behind the entries; the result is their number,
 * below 0 if folder or room is missing. */
s32 CdvdFile_readFolder(void **archive, s32 *result, const char *path, DirectoryEntry *entries, s32 maxEntries,
                  u32 maxNameBytes) {
    s32 directory;
    s32 count;
    s32 child;
    s32 file;
    u32 used;
    DirectoryEntry *entry;
    char **names;
    char *text;
    char *name;

    directory = vfi_openDirectory(*archive, path);
    *result = directory;
    if (directory >= 0) {
        count = vfi_countDirectories(*archive, directory);
        count += vfi_countFiles(*archive, directory);
        if (maxEntries < count) {
            *result = -2;
            return 1;
        }
        used = 0;
        for (child = 0; (child = vfi_nextDirectory(*archive, directory, child)) >= 0;) {
            used += strlen(vfi_getDirectoryName(*archive, child)) + 1;
            if (maxNameBytes < used) {
                *result = -3;
                return 1;
            }
        }
        for (file = 0; (file = vfi_nextFile(*archive, directory, file)) >= 0;) {
            used += strlen(vfi_getFileName(*archive, file)) + 1;
            if (maxNameBytes < used) {
                *result = -4;
                return 1;
            }
        }
        *result = count;
        entry = entries;
        names = (char **)(entries + count);
        text = (char *)(names + count);
        for (child = 0; (child = vfi_nextDirectory(*archive, directory, child)) >= 0;) {
            memset(entry, 0, sizeof(*entry));
            *names = text;
            entry->mode = 0x1000;
            names++;
            entry++;
            name = vfi_getDirectoryName(*archive, child);
            strcpy(text, name);
            text += strlen(name) + 1;
        }
        for (file = 0; (file = vfi_nextFile(*archive, directory, file)) >= 0;) {
            memset(entry, 0, sizeof(*entry));
            *names = text;
            entry->mode = 0x2000;
            names++;
            entry++;
            name = vfi_getFileName(*archive, file);
            strcpy(text, name);
            text += strlen(name) + 1;
        }
    }
    return 1;
}
