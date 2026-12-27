#ifndef GAME_FILES_FILE_READ_H
#define GAME_FILES_FILE_READ_H

#include "common.h"

/*
 * Reading files. There is one FileReader in the game, fileReader(). It offers four ways to read:
 *
 *   whole files      FileReader_load queues a file; FileReader_update reads one after the other, a step for each frame.
 *                    The reader remembers every file by its path until it is freed, so a second load of the same file
 *                    costs nothing. A file whose name ends in ".sz" is unpacked and then known without that ending.
 *   preloaded files  FileReader_preload reads files into free memory before anyone asks for them; a later
 *                    FileReader_load copies them from there. FileReader_endPreload gives the memory back.
 *   chunk files      big files made of pieces of one size (pictures of the shop, of the monkey book and of the stages,
 *                    data of the cinema). Only some pieces are in memory at a time; users ask for a piece by its number.
 *   open file        one file that is read piece by piece, for streamed sound.
 *
 * A path begins with a slash, or it is relative to the current directory of the reader, which the game never sets. (The path
 * for FileReader_preload has to begin with a slash, and a chunk file never looks at the current directory.) On the disc all
 * these files lie below fileRootPath, for example "debug/us/", a directory for each language; what several European languages
 * share lies in "debug/uk/". Only FileReader_openFile gets the whole path, with "debug/us/".
 */

#ifdef __cplusplus

/* Where the bytes of a file go. The reader calls alloc and release; the virtual functions below do the work. */
class FileReadAllocator {
public:
    s32 count;                                                  /* 0x04: blocks in use */

    FileReadAllocator() : count(0) {}
    virtual void *doalloc(int size, const char *name) = 0;      /* 0x00 */
    virtual void dofree(void *block) = 0;                       /* 0x04 */
    virtual void *dorealloc(void *block, int size) = 0;         /* 0x08: 0 if there is no room for the new size */
    virtual int getFree() = 0;                                  /* 0x0C: bytes in the largest free piece */
    virtual ~FileReadAllocator();                               /* 0x10, 0x14 */

    void *alloc(int size, const char *name)
    {
        ++count;
        return doalloc(size, name);
    }
    void release(void *block)
    {
        --count;
        dofree(block);
    }
};

/* Files go into the ordinary heap. FileReader_getDefaultAllocator returns the only one of these. */
class FileReadDefaultAllocator : public FileReadAllocator {
public:
    virtual void *doalloc(int size, const char *name);
    virtual void dofree(void *block);
    virtual void *dorealloc(void *block, int size);
    virtual int getFree();
};

/* Files go one behind the other into a buffer of its owner. They cannot be freed one by one, only all together. */
class FileReadBufferAllocator : public FileReadAllocator {
public:
    u8 *begin;                                                  /* 0x08 */
    u8 *next;                                                   /* 0x0C: the first free byte */
    u8 *last;                                                   /* 0x10: the block that was handed out last */
    s32 size;                                                   /* 0x14 */

    virtual void *doalloc(int size, const char *name);
    virtual void dofree(void *block);
    virtual void *dorealloc(void *block, int size);
    virtual int getFree();
};

#else
typedef struct FileReadAllocator FileReadAllocator;
typedef struct FileReadBufferAllocator FileReadBufferAllocator;
#endif

/* The states of a file. */
enum FileDataState {
    FILE_DATA_NEW = 0,
    FILE_DATA_QUEUED = 1,
    FILE_DATA_LOADED = 2
};

/* What the reader knows about a file that was asked for. */
struct FileData;

/* The loaded files of one directory: FileReader_listDirectory fills it, then for (; !FileList_atEnd; FileList_next). */
typedef struct FileList {
    struct FileListState *state;
#ifdef __cplusplus
    FileList();
    ~FileList();
#endif
} FileList;

/* The one object. Behind it stand the lists of files and requests, see src/game/files/file_read. */
typedef struct FileReader {
    struct FileReaderImpl *impl;                                /* 0x00 */
    FileReadAllocator *defaultAllocator;                        /* 0x04 */
#ifdef __cplusplus
    FileReader();
#endif
} FileReader;

#ifdef __cplusplus
extern "C" {
#endif

/* The reader of the game; made at the first call. */
FileReader *fileReader(void);

/* Files are read from "debug/<language>/" from now on ("jp", "us", "uk", ...). */
void FileReader_setLanguage(FileReader *self, const char *language);

/* The current directory, for paths that do not begin with a slash. Nothing in the game calls these two. */
void FileReader_setDirectory(FileReader *self, const char *path);
const char *FileReader_getDirectory(FileReader *self);

/* Whole files. later = 0: the file is read now and the result is its data. Otherwise it is queued, and the result is 0
 * unless it is there already. The file has to exist: one that cannot be read stays at the front of the queue for ever, so
 * that no file behind it is read, and with later = 0 the call never returns. */
void *FileReader_load(FileReader *self, const char *path, FileReadAllocator *allocator, s32 later);
/* Whether the disc has such a file; waits for the answer. */
s32 FileReader_exists(FileReader *self, const char *path);
/* All files of a directory (path = 0: the current one), without those of the directories below it. The directory has to
 * exist, and only 64 of its entries are read. */
s32 FileReader_loadDirectory(FileReader *self, const char *path, FileReadAllocator *allocator, s32 later);
/* Free a file, or a directory with all its files; 0 if the reader does not know it. The file may not be in the queue any more:
 * its task would go on to use what was freed. */
s32 FileReader_free(FileReader *self, const char *path);
s32 FileReader_freeDirectory(FileReader *self, const char *path);
/* Puts the files of a directory that were loaded into the list, sorted by name; only those with this extension, unless it is 0
 * or "*". A file that is still in the queue is there too, with 0 as its data. Returns 0 if the reader knows no file of the
 * directory. */
s32 FileReader_listDirectory(FileReader *self, FileList *list, const char *path, const char *extension);
/* Whether all whole files that were asked for are there; with wait != 0 it reads them first. isIdle is the same without
 * waiting. */
s32 FileReader_isLoaded(FileReader *self, u8 wait);
s32 FileReader_isIdle(FileReader *self);

/* The allocator of the ordinary heap, for FileReader_load. */
FileReadAllocator *FileReader_getDefaultAllocator(FileReader *self);
/* One step for the preloaded files, for each chunk file and for the first whole file of the queue; called once for each
 * frame. */
void FileReader_update(FileReader *self);

/* Preloaded files. The first two always return 0; if there is not enough free memory, they do nothing. endPreload gives the
 * memory back. isPreloaded says whether all of them are read; nothing in the game calls it. */
s32 FileReader_preload(FileReader *self, const char *path);
s32 FileReader_preloadDirectory(FileReader *self, const char *path);
void FileReader_endPreload(FileReader *self);
s32 FileReader_isPreloaded(FileReader *self, u8 wait);

/* Chunk files; four can be open, with the numbers 0 to 3. openChunkFile returns the number, or -1 if all are in use.
 * headSize: bytes at the start of the file to read at once (0 or less: none). count: how many chunks fit into memory. Pass
 * 0 or less for count if only the head says how big the chunks are, and call setChunkSize when it is there. */
s32 FileReader_openChunkFile(FileReader *self, const char *path, FileReadAllocator *allocator, s32 headSize, s32 chunkSize,
                             s32 count);
s32 FileReader_closeChunkFile(FileReader *self, s32 file);
/* packedSize: bytes of a chunk in the file if the chunks are packed, else 0. */
void FileReader_setChunkSize(FileReader *self, s32 file, s32 chunkSize, s32 count, s32 packedSize);
void *FileReader_getChunkFileHead(FileReader *self, s32 file);
void FileReader_requestChunk(FileReader *self, s32 file, s32 chunk);
/* For each request one release. */
s32 FileReader_releaseChunk(FileReader *self, s32 file, s32 chunk);
/* 0 as long as the chunk is not there. */
void *FileReader_getChunk(FileReader *self, s32 file, s32 chunk);
/* One step for each chunk file, or with wait != 0 everything that is still to be read. Result: whether one of them has
 * nothing left to read, or that none is open. */
s32 FileReader_updateChunkFiles(FileReader *self, u8 wait);

/* The open file; there can be only one. openFile waits and returns its number, 0, or below 0 if that failed; the others do
 * nothing for a number below 0. partStart, partEnd: where the sound begins and ends in a file with many sounds (the European
 * version has them in stream.bin), or both 0. */
#ifdef VERSION_SCPS_15096
s32 FileReader_openFile(FileReader *self, const char *path);
#else
s32 FileReader_openFile(FileReader *self, const char *path, s32 partStart, s32 partEnd);
#endif
s32 FileReader_closeFile(FileReader *self, s32 file);
/* Begins to read; FileReader_isFileReady says when the bytes are there. toIop: the buffer lies in the memory of the second
 * processor, where the sound driver runs. */
s32 FileReader_readFile(FileReader *self, s32 file, void *buffer, s32 size, u8 toIop);
/* Nothing in the game calls it. */
s32 FileReader_seekFile(FileReader *self, s32 file, s32 offset, s32 whence);
s32 FileReader_isFileReady(FileReader *self, s32 file);
/* Its number for the functions of file_system.h. */
s32 FileReader_getFileHandle(FileReader *self, s32 file);

/* The list of a directory. */
void FileList_rewind(FileList *self);
s32 FileList_atEnd(FileList *self);
void FileList_next(FileList *self);
/* The present file. The name is without the extension, the extension without its point. */
const char *FileList_getName(FileList *self);
const char *FileList_getExtension(FileList *self);
void *FileList_getData(FileList *self);
s32 FileList_getSize(FileList *self);
/* The file with this name (without extension), or 0. */
void *FileList_findData(FileList *self, const char *name);
s32 FileList_findSize(FileList *self, const char *name);

/* Gives up all files in the buffer. */
void FileReadBufferAllocator_clear(FileReadBufferAllocator *self);

#ifdef __cplusplus
}
#endif

#endif
