#ifndef GAME_SYSTEM_VFI_ARCHIVE_H
#define GAME_SYSTEM_VFI_ARCHIVE_H

#include "common.h"

/*
 * The index of an archive on the disc ("VFI", probably virtual file index): one big file holds many small ones, and this
 * table says where each of them begins. CdvdFile and SoundStream keep one index each in memory.
 *
 * The index is one block of memory without pointers. All offsets are in bytes:
 *   VfiArchive, which ends with one VfiHash for each file, sorted by hash
 *   the file records (VfiFile), all files of one directory one behind the other
 *   the directory records (VfiDirectory), each directory in front of everything below it; the first one is the root
 *
 * A "handle" of a file or a directory is the offset of its record from the first record of its kind.
 */

enum { VFI_MAGIC = 0x494656 }; /* "VFI" */

struct VfiHash {
    u16 hash;               /* 0x0: vfi_hashPath of the whole path */
    u16 file;               /* 0x2: the handle of the file / 4 */
};

struct VfiArchive {
    s32 magic;              /* 0x00: VFI_MAGIC */
    s32 unknown_04;
    s32 indexSectors;       /* 0x08: length of the index itself, in sectors of 2048 bytes */
    s32 unknown_0C;         /* vfi_checkHeader returns it too; CdvdFile does not look at it */
    u16 fileCount;          /* 0x10 */
    u16 directoryCount;     /* 0x12 */
    s32 filesOffset;        /* 0x14: from the start of the index to the first VfiFile */
    s32 directoriesOffset;  /* 0x18: from the start of the index to the first VfiDirectory */
    s32 unknown_1C;
    VfiHash hashes[1];      /* 0x20: fileCount of them */
};

struct VfiFile {
    u16 recordSize;         /* 0x0: up to the next record */
    u16 directory;          /* 0x2: handle of the directory it lies in */
    s32 sector;             /* 0x4: from the start of the archive */
    s32 size;               /* 0x8: in bytes */
    char name[1];           /* 0xC: without the directories, ends with 0 */
};

struct VfiDirectory {
    u16 recordSize;         /* 0x0: up to the next record */
    u16 treeSize;           /* 0x2: this record and those of all directories below it */
    u16 parent;             /* 0x4: handle of the directory above */
    u16 firstFile;          /* 0x6: handle of its first file / 4; 0: it has none */
    char name[1];           /* 0x8: ends with 0 */
};

extern "C" {

/* Checks the magic. 0 and the two numbers of the header if it is an index, -1 if not. Each address may be 0. */
s32 vfi_checkHeader(const VfiArchive *archive, s32 *indexSectors, s32 *unknown_0C);

/* The record of a file; 0 if there is none with this path. Slashes at the start of a path are ignored everywhere. */
VfiFile *vfi_findFile(VfiArchive *archive, const char *path);

/* The handle of a file, -1 if there is none with this path. */
s32 vfi_openFile(VfiArchive *archive, const char *path);

/* Where a file lies. 0, or -1 for a handle below 0. Each address may be 0. */
s32 vfi_getFilePosition(VfiArchive *archive, s32 file, s32 *sector, s32 *size);

/* The handle of a directory, -1 if there is none with this path. */
s32 vfi_openDirectory(VfiArchive *archive, const char *path);

s32 vfi_countDirectories(VfiArchive *archive, s32 directory);
s32 vfi_countFiles(VfiArchive *archive, s32 directory);

/* Step through what lies directly in a directory: pass 0 first, then the handle returned last. -1 after the last one. */
s32 vfi_nextDirectory(VfiArchive *archive, s32 directory, s32 previous);
s32 vfi_nextFile(VfiArchive *archive, s32 directory, s32 previous);

char *vfi_getDirectoryName(VfiArchive *archive, s32 directory);
char *vfi_getFileName(VfiArchive *archive, s32 file);

}

#endif
