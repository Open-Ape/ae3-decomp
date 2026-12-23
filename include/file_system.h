#ifndef FILE_SYSTEM_H
#define FILE_SYSTEM_H

/* fileSystem(): the file system object of the game, for C and C++. It is made on the first use.

   The class name is known: func_001DB074 and others pass the object to FileSystem::cacheFile, whose name is in the
   game's own text. */

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif
struct FileSystem;
extern struct FileSystem D_00771798;
extern s8 D_0072C7A0; /* set when the object has been made */
void func_0049A688(struct FileSystem *files);
#ifdef __cplusplus
}
#endif

static inline struct FileSystem *fileSystem(void)
{
    if (!D_0072C7A0) {
        func_0049A688(&D_00771798);
        D_0072C7A0 = 1;
    }
    return &D_00771798;
}

#endif
