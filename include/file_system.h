#ifndef FILE_SYSTEM_H
#define FILE_SYSTEM_H

/* fileSystem(): the file system object of the game, for C and C++. It is made on the first use.

   The class name is known: FileSystem_openOnDisc and others pass the object to FileSystem::cacheFile, whose name is in the
   game's own text. */

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif
struct FileSystem;
extern struct FileSystem theFileSystem;
extern s8 theFileSystemExists; /* set when the object has been made */
void FileSystem_construct(struct FileSystem *files);
#ifdef __cplusplus
}
#endif

static inline struct FileSystem *fileSystem(void)
{
    if (!theFileSystemExists) {
        FileSystem_construct(&theFileSystem);
        theFileSystemExists = 1;
    }
    return &theFileSystem;
}

#endif
