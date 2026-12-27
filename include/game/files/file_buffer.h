#ifndef GAME_FILES_FILE_BUFFER_H
#define GAME_FILES_FILE_BUFFER_H

#include "game/types.h"

/*
 * A whole file in memory, the simple way: the constructor of FileBuffer reads the file and waits until it is there; the
 * destructor gives the memory back.
 *
 *     FileBuffer *file = new FileBuffer(path, FileBuffer_getDefaultAllocator());
 *     if (file->data) ...
 *     delete file;
 *
 * The path is one for the file system (file_system.h). What has to be loaded without waiting uses the FileReader instead.
 */

#ifdef __cplusplus

/* Where the memory for a file comes from. The class name is made up after that of the only class below it. */
struct FileBufferAllocator {
    virtual void *alloc(int size, const char *name) = 0;        /* +00 */
    virtual void free(void *block) = 0;                         /* +04 */
};

/* From the ordinary heap. The name of the file becomes the name of the block. */
struct MemoryManagerFileBufferAllocator : FileBufferAllocator {
    virtual void *alloc(int size, const char *name);
    virtual void free(void *block);
};

#else
typedef struct FileBufferAllocator FileBufferAllocator;
#endif

typedef struct FileBuffer {
    char *data;             /* 0x0: the file; 0 if it could not be read */
    s32 size;               /* 0x4: bytes */
    FileBufferAllocator *allocator;     /* 0x8 */

#ifdef __cplusplus
    /* needsKind: gives up if the file system does not say what kind of file it is; false everywhere. */
    FileBuffer(const char *path, FileBufferAllocator *allocator, bool needsKind = false);
    ~FileBuffer();
#endif
} FileBuffer;

/* The lines of a text file. Nothing in the game uses it. */
typedef struct FileLines {
    struct FileLinesData *lines;

#ifdef __cplusplus
    FileLines(const char *path);
    ~FileLines();
    s32 getCount();
    const char *getLine(u32 index);
#endif
} FileLines;

#ifdef __cplusplus
extern "C" {
#endif

/* The one that takes memory from the ordinary heap. */
FileBufferAllocator *FileBuffer_getDefaultAllocator(void);

/* What is behind the last slash. */
const char *FileBuffer_getFileName(const char *path);

/* The constructor and the destructor for sources in C. */
void FileBuffer_construct(FileBuffer *self, const char *path, FileBufferAllocator *allocator, u8 needsKind);
void FileBuffer_destruct(FileBuffer *self);

#ifdef __cplusplus
}
#endif

#endif
