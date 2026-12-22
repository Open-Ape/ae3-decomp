#include "common.h"

typedef struct DirectoryEntry {
    s32 mode;
    u8 pad04[0x3C];
} DirectoryEntry;

s32 func_00100994(void *archive, const char *path);
s32 func_00100A88(void *archive, s32 directory);
s32 func_00100AD4(void *archive, s32 directory);
s32 func_00100B24(void *archive, s32 directory, s32 previous);
s32 func_00100B64(void *archive, s32 directory, s32 previous);
char *func_00100BBC(void *archive, s32 directory);
char *func_00100BD4(void *archive, s32 file);
void *memset(void *, s32, u32);
char *strcpy(char *, const char *);
u32 strlen(const char *);

s32 func_001D908C(void **archive, s32 *result, const char *path, DirectoryEntry *entries, s32 maxEntries,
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

    directory = func_00100994(*archive, path);
    *result = directory;
    if (directory >= 0) {
        count = func_00100A88(*archive, directory);
        count += func_00100AD4(*archive, directory);
        if (maxEntries < count) {
            *result = -2;
            return 1;
        }
        used = 0;
        for (child = 0; (child = func_00100B24(*archive, directory, child)) >= 0;) {
            used += strlen(func_00100BBC(*archive, child)) + 1;
            if (maxNameBytes < used) {
                *result = -3;
                return 1;
            }
        }
        for (file = 0; (file = func_00100B64(*archive, directory, file)) >= 0;) {
            used += strlen(func_00100BD4(*archive, file)) + 1;
            if (maxNameBytes < used) {
                *result = -4;
                return 1;
            }
        }
        *result = count;
        entry = entries;
        names = (char **)(entries + count);
        text = (char *)(names + count);
        for (child = 0; (child = func_00100B24(*archive, directory, child)) >= 0;) {
            memset(entry, 0, sizeof(*entry));
            *names = text;
            entry->mode = 0x1000;
            names++;
            entry++;
            name = func_00100BBC(*archive, child);
            strcpy(text, name);
            text += strlen(name) + 1;
        }
        for (file = 0; (file = func_00100B64(*archive, directory, file)) >= 0;) {
            memset(entry, 0, sizeof(*entry));
            *names = text;
            entry->mode = 0x2000;
            names++;
            entry++;
            name = func_00100BD4(*archive, file);
            strcpy(text, name);
            text += strlen(name) + 1;
        }
    }
    return 1;
}
