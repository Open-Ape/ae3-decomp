/*
 * Finds files and directories in the index of an archive ("VFI", see the header). The class CdvdFile uses it to open files on
 * the disc and to list directories, SoundStream to find music and speech.
 *
 * A file is found by the CRC-16 of its whole path; the names are compared only to be sure. Directories have no hash: they are
 * searched one by one.
 */
#include "game/system/vfi_archive.h"

extern "C" {

extern const u16 vfi_crcTable[256]; /* polynomial 0x1021, lowest bit first */

s32 strcmp(const char *, const char *);

/* The hash of a path. Several slashes in a row count as one. */
u32 vfi_hashPath(const char *path)
{
    const u8 *text = (const u8 *)path;
    u32 crc = 0xFFFF;
    /* matching device: a fixed register keeps the mask in front of the comparison with the slash. */
    register s32 c asm("t5");

    while ((c = *text) != 0) {
        crc = (crc >> 8) ^ vfi_crcTable[(c ^ crc) & 0xFF];
        if ((u8)c == '/') {
            while (*++text == '/') {
            }
        } else {
            text++;
        }
    }
    return crc;
}

/* A slash ends the name of a directory in a path, as 0 ends a text: returns 0 for it, any other character as it is. */
s8 vfi_endOfName(s8 c)
{
    return c == '/' ? 0 : c;
}

/* Compares two names of files or directories. 0 if they are equal, or if `b` begins with the whole name `a`. */
s32 vfi_compareNames(const char *a, const char *b)
{
    s32 x, y;
    while ((x = vfi_endOfName(*a++)) == (y = vfi_endOfName(*b++))) {
        if (!vfi_endOfName(*a))
            return 0;
    }
    return x - y;
}

/* The start of the last name in front of `end` in a path that begins at `path`; slashes at the end do not count. */
char *vfi_previousName(const char *path, const char *end)
{
    const char *p = end;
    p--;
    while (path < p && *p == '/')
        p--;
    while (path < p && *p != '/')
        p--;
    if (*p == '/')
        p++;
    return (char *)p;
}

/* The start of the last name of a path: "b" of "a/b" and of "a/b/". */
char *vfi_lastName(const char *path)
{
    const char *last = path;
    const char *p = path;
    while (*p != 0) {
        if (*p == '/')
            last = p + 1;
        p++;
    }
    if (last == p)
        last = vfi_previousName(path, last);
    return (char *)last;
}

/*
 * Whether a directory is another one than the path says. `name` is the name of the directory inside of `path`; from there it
 * goes up through both, name by name. A name that is only the beginning of the other counts as equal.
 */
s32 vfi_isOtherDirectory(u8 *directories, VfiDirectory *directory, const char *path, const char *name)
{
    for (;;) {
        const char *a = name;
        const char *b = directory->name;
        if (*a != '/') {
            while (*b != 0) {
                char ca = *a++;
                char cb = *b++;
                if (ca != cb)
                    goto different;
                if (*a == '/')
                    break;
            }
        }
        if (path == name)
            return 0;
        directory = (VfiDirectory *)(directories + directory->parent);
        name = vfi_previousName(path, name);
    }
different:
    return 1;
}

VfiFile *vfi_findFile(VfiArchive *archive, const char *path)
{
    s32 low = 0;
    s32 high = archive->fileCount;

    while (*path == '/')
        path++;
    u32 hash = vfi_hashPath(path);
    while (low < high) {
        s32 middle = (low + high) / 2;
        if (hash == archive->hashes[middle].hash) {
            /* Different paths can have the same hash: begin with the first one of them. */
            s32 i = middle - 1;
            char *name = vfi_lastName(path);
            u8 *files = (u8 *)archive + archive->filesOffset;
            u8 *directories = (u8 *)archive + archive->directoriesOffset;
            for (;;) {
                if (i < 0)
                    break;
                if (archive->hashes[i].hash != hash)
                    break;
                middle = i;
                i--;
            }
            for (i = middle; i < archive->fileCount; i++) {
                VfiHash *entry = &archive->hashes[i];
                if (entry->hash != hash)
                    break;
                VfiFile *file = (VfiFile *)(files + entry->file * 4);
                if (strcmp(name, file->name) == 0) {
                    u32 directory = file->directory;
                    if (vfi_isOtherDirectory(directories, (VfiDirectory *)(directories + directory), path,
                                             vfi_previousName(path, name)) == 0)
                        return file;
                }
            }
            return 0;
        }
        if (hash < archive->hashes[middle].hash)
            high = middle;
        else
            low = middle + 1;
    }
    return 0;
}

s32 vfi_checkHeader(const VfiArchive *archive, s32 *indexSectors, s32 *unknown_0C)
{
    if (archive->magic != VFI_MAGIC)
        return -1;
    if (indexSectors)
        *indexSectors = archive->indexSectors;
    if (unknown_0C)
        *unknown_0C = archive->unknown_0C;
    return 0;
}

s32 vfi_openFile(VfiArchive *archive, const char *path)
{
    VfiFile *file = vfi_findFile(archive, path);
    if (file == 0)
        return -1;
    return (u8 *)file - ((u8 *)archive + archive->filesOffset);
}

s32 vfi_getFilePosition(VfiArchive *archive, s32 file, s32 *sector, s32 *size)
{
    VfiFile *record = (VfiFile *)((u8 *)archive + archive->filesOffset + file);
    if (file < 0)
        return -1;
    if (sector)
        *sector = record->sector;
    if (size)
        *size = record->size;
    return 0;
}

s32 vfi_openDirectory(VfiArchive *archive, const char *path)
{
    VfiDirectory *directory = (VfiDirectory *)((u8 *)archive + archive->directoriesOffset);
    u8 *directories = (u8 *)directory;

    while (*path == '/')
        path++;
    char *name = vfi_lastName(path);
    for (s32 i = 0; i < archive->directoryCount; i++) {
        if (vfi_compareNames(name, directory->name) == 0) {
            VfiDirectory *parent = (VfiDirectory *)(directories + directory->parent);
            if (vfi_isOtherDirectory(directories, parent, path, vfi_previousName(path, name)) == 0)
                return (u8 *)directory - directories;
        }
        directory = (VfiDirectory *)((u8 *)directory + directory->recordSize);
    }
    return -1;
}

/* How many directories lie directly in this one. */
s32 vfi_countDirectories(VfiArchive *archive, s32 directory)
{
    u8 *record = (u8 *)archive + archive->directoriesOffset + directory;
    u16 ownSize = ((VfiDirectory *)record)->recordSize;
    u16 rest = ((VfiDirectory *)record)->treeSize - ownSize;
    s32 count = 0;
    record += ownSize;
    while (rest != 0) {
        u16 size = ((VfiDirectory *)record)->treeSize;
        count++;
        rest -= size;
        record += size;
    }
    return count;
}

/* How many files lie directly in this directory. */
s32 vfi_countFiles(VfiArchive *archive, s32 directory)
{
    s32 wanted = directory & 0xFFFF;
    s32 count = 0;
    u16 firstFile = ((VfiDirectory *)((u8 *)archive + archive->directoriesOffset + directory))->firstFile;
    u8 *file = (u8 *)archive + archive->filesOffset;
    if (firstFile == 0)
        return 0;
    file += firstFile * 4;
    while (((VfiFile *)file)->directory == wanted) {
        file += ((VfiFile *)file)->recordSize;
        count++;
    }
    return count;
}

s32 vfi_nextDirectory(VfiArchive *archive, s32 directory, s32 previous)
{
    u8 *directories = (u8 *)archive + archive->directoriesOffset;
    VfiDirectory *record = (VfiDirectory *)(directories + directory);
    s32 end = directory + record->treeSize;

    if (previous == 0) {
        previous = directory + record->recordSize;
    } else {
        record = (VfiDirectory *)(directories + previous);
        previous = previous + record->treeSize;
    }
    return previous < end ? previous : -1;
}

s32 vfi_nextFile(VfiArchive *archive, s32 directory, s32 previous)
{
    u16 wanted = directory;
    VfiDirectory *record = (VfiDirectory *)((u8 *)archive + archive->directoriesOffset + directory);
    u8 *files = (u8 *)archive + archive->filesOffset;
    VfiFile *file;
    if (previous == 0) {
        u16 firstFile = record->firstFile;
        if (firstFile == 0)
            return -1;
        previous = firstFile * 4;
    } else {
        file = (VfiFile *)(files + previous);
        previous += file->recordSize;
    }
    file = (VfiFile *)(files + previous);
    return file->directory == wanted ? previous : -1;
}

char *vfi_getDirectoryName(VfiArchive *archive, s32 directory)
{
    return ((VfiDirectory *)((u8 *)archive + archive->directoriesOffset + directory))->name;
}

char *vfi_getFileName(VfiArchive *archive, s32 file)
{
    return ((VfiFile *)((u8 *)archive + archive->filesOffset + file))->name;
}

}
