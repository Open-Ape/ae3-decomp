/*
 * Writes the recording of a controller to its file. A part of texture_animation.cpp; it stands here because it matches only with
 * -fforce-addr. The Japanese version has no such function: it writes a recording part by part.
 */
#include "game/types.h"

#ifndef VERSION_SCPS_15096
struct FileSystem;

struct PadData {
    u16 buttons;
    u8 sticks[4];
};

struct PadRecorder {
    const char *file;
    PadData *data;
    s32 count;
};

extern "C" {
/* The file system works on requests: one function makes a request, the next waits for it, then comes the result. */
extern FileSystem theFileSystem;
extern s8 theFileSystemExists;                                   /* it is made */
void FileSystem_construct(FileSystem *);
bool FileSystem_open(FileSystem *, u32 *request, const char *file, s32 mode, s32 rights, s32 size, s32, s32);     /* open */
bool FileSystem_write(FileSystem *, u32 *request, s32 handle, const void *data, s32 size, bool);                   /* write */
bool FileSystem_close(FileSystem *, u32 *request, s32 handle);                                                     /* close */
bool FileSystem_wait(FileSystem *, u32 request, u8, s32);                                                         /* wait */
u8 FileSystem_getResult(FileSystem *, u32 request, s32 *result);
bool FileSystem_release(FileSystem *, u32 request);                                                                  /* forget */
void MemoryManager_free(void *memory);

/* If the file cannot be written, the memory of the recording is not given back. */
void PadRecorder_save(PadRecorder *self)
{
    u32 request;
    s32 handle, result;
    s32 size;

    if (!theFileSystemExists) {
        FileSystem_construct(&theFileSystem);
        theFileSystemExists = 1;
    }
    size = self->count * sizeof(PadData);
    if (FileSystem_open(&theFileSystem, &request, self->file, 0x602, 0777, size, 0, 0)
        && FileSystem_wait(&theFileSystem, request, 1, 0)
        && FileSystem_getResult(&theFileSystem, request, &handle) && handle >= 0) {
        FileSystem_release(&theFileSystem, request);
        if (FileSystem_write(&theFileSystem, &request, handle, self->data, size, 0)
            && FileSystem_wait(&theFileSystem, request, 1, 0)
            && FileSystem_getResult(&theFileSystem, request, &result) && result >= 0) {
            FileSystem_release(&theFileSystem, request);
            if (FileSystem_close(&theFileSystem, &request, handle)
                && FileSystem_wait(&theFileSystem, request, 1, 0)
                && FileSystem_getResult(&theFileSystem, request, &result) && result >= 0) {
                FileSystem_release(&theFileSystem, request);
                MemoryManager_free(self->data);
            }
        }
    }
}
}
#endif
