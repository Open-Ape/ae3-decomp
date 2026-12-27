#ifndef GAME_FILES_FILE_CONTROL_H
#define GAME_FILES_FILE_CONTROL_H

#include "game/files/file_system.h"

/*
 * The connection of FileControl_default (file_system.h) to file3.irx on the second processor: the game calls
 * FileControl_default::initializeSifCmd once, right after that module was started.
 *
 * And FileControl_cdvd, probably an older way to read files, which nothing in the finished game uses: it has the functions
 * of a FileControl, but reads from the disc with CdvdFile and waits until that is done.
 */

typedef struct FileControl_cdvd FileControl_cdvd;       /* its functions use no field */

#ifdef __cplusplus

/* The archive DATA.BIN on the disc: where it is, and its table of contents. */
struct CdvdFile {
    u8 *contents;           /* 0x0: the table of contents */
    u8 *sector;             /* 0x4: 0x800 bytes for the last piece of a file */
    void *iopContents;      /* 0x8: a copy of the table in the memory of the second processor */
    u32 firstSector;        /* 0xC: where the archive begins on the disc */

    CdvdFile() : contents(0), sector(0), iopContents(0), firstSector(0) {}

    static CdvdFile &instance()
    {
        static CdvdFile file;
        return file;
    }
};

extern "C" {
#endif

/*
 * The functions have the parameters of those in FileControl, without onDisc. All of them return true. The work is done when
 * they return, and *request is not the number of a request but the result itself: 0, or the number of bytes or entries; below
 * 0 an error. getResult only hands it on.
 */
b8 FileControl_cdvd_update(FileControl_cdvd *self);
b8 FileControl_cdvd_wait(FileControl_cdvd *self, s32 request, u8 block);
b8 FileControl_cdvd_getInfo(FileControl_cdvd *self, s32 *request, const char *path, FileInfo *info);
/* maxNameBytes: room for the names, which are written behind the entries. */
b8 FileControl_cdvd_readFolder(FileControl_cdvd *self, s32 *request, const char *path, void *entries, s32 maxEntries,
                                s32 maxNameBytes);
/* offset is ignored: it always reads from the beginning of the file. The result is size, even if the file is shorter. */
b8 FileControl_cdvd_readFile(FileControl_cdvd *self, s32 *request, const char *path, void *target, s32 offset, s32 size);
b8 FileControl_cdvd_getProgress(FileControl_cdvd *self, s32 request, s32 *bytes);
b8 FileControl_cdvd_getResult(FileControl_cdvd *self, s32 request, s32 *result);
b8 FileControl_cdvd_release(FileControl_cdvd *self, s32 request);

#ifdef __cplusplus
}
#endif

#endif
