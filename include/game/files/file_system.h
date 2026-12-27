#ifndef GAME_FILES_FILE_SYSTEM_H
#define GAME_FILES_FILE_SYSTEM_H

#include "game/types.h"

/*
 * Files: every access of the game to a file goes through one object, fileSystem().
 *
 * All requests work without waiting. A call such as FileSystem_read only sends the request and writes its number to *request;
 * the module file3.irx on the second processor (IOP) does the work. Then:
 *
 *     s32 request, bytes;
 *     FileSystem_read(files, &request, file, target, size, false);
 *     FileSystem_wait(files, request, true, 0);       // or false once for each frame, until it returns true
 *     FileSystem_getResult(files, request, &bytes);   // the result of the request; below 0 is an error
 *     FileSystem_release(files, request);             // always, there are only 16 requests at a time
 *
 * A call returns false if there is no room for the request.
 *
 * FileSystem keeps three folders: for reading, for writing and for a cache. It drops the device of each path that it gets
 * ("host0:") and puts the folder in front of the rest. In the finished game the device and the folder for reading are empty
 * texts, all reading goes to the archive DATA.BIN on the disc, and there is no control for writing: the functions that write
 * must not be called. They and the cache served the development.
 */

/* What FileSystem_getInfo writes: sceIoStat of the SDK, 0x40 bytes. */
typedef struct FileInfo {
    u32 mode;               /* 0x00: kind and rights; & 0xF000: 0x1000 folder, 0x2000 file */
    u32 attributes;         /* 0x04 */
    u32 size;               /* 0x08: bytes */
    u8 created[8];          /* 0x0C */
    u8 accessed[8];         /* 0x14 */
    u8 modified[8];         /* 0x1C: byte 0 is unused, then second, minute, hour, day, month, year (2 bytes) */
    u32 sizeHigh;           /* 0x24 */
    u32 deviceData[6];      /* 0x28 */
} FileInfo;

/* How a file is opened (sceOpen). */
enum FileOpenFlags {
    FILE_READ = 1,
    FILE_WRITE = 2,
    FILE_CREATE = 0x200,
    FILE_TRUNCATE = 0x400
};

/* The value of FileControl::lastRequest: 0 after release. */
enum FileRequestKind {
    FILE_REQUEST_NONE = 0,
    FILE_REQUEST_GET_INFO = 1,
    FILE_REQUEST_READ_FOLDER = 2,
    FILE_REQUEST_READ_FILE = 3,
    FILE_REQUEST_WRITE_FILE = 4,
    FILE_REQUEST_CREATE_FILE = 5,
    FILE_REQUEST_OPEN = 6,
    FILE_REQUEST_CLOSE = 7,
    FILE_REQUEST_SEEK = 8,
    FILE_REQUEST_READ = 9,
    FILE_REQUEST_WRITE = 10,
    FILE_REQUEST_SET_PAUSED = 11
};

/* FileSystem marks the numbers of requests and of files with the control that they belong to. */
enum {
    FILE_OF_WRITER = 0x20000000,
    FILE_OF_READER = 0x40000000,
    FILE_NUMBER_MASK = 0x9FFFFFFF
};

typedef struct FileSystem FileSystem;

#ifdef __cplusplus

/*
 * A way to reach files: the base class of FileControl_default. The virtual functions start a request and write its number to
 * *request. onDisc: the path is one of the archive on the disc (CdvdFile), not one of the device in front of it.
 * The functions with an ordinary name also remember the kind of the request.
 */
struct FileControl {
    virtual s32 update();                                                               /* +00 */
    virtual bool wait(s32 request, u8 block, s32 unused);                               /* +04 */
    virtual bool startGetInfo(s32 *request, const char *path, FileInfo *info, s32 onDisc);          /* +08 */
    virtual bool startReadFolder(s32 *request, const char *path, void *entries, s32 maxEntries, s32 maxNameBytes,
                                 s32 onDisc);                                           /* +0C */
#ifdef VERSION_SCPS_15096
    virtual bool startReadFile(s32 *request, const char *path, void *target, s32 offset, s32 size, s32 onDisc);
#else
    virtual bool startReadFile(s32 *request, const char *path, void *target, s32 offset, s32 size, u8 toIop,
                               s32 onDisc);                                             /* +10 */
#endif
    virtual bool startWriteFile(s32 *request, const char *path, const void *data, s32 offset, s32 size);    /* +14 */
    virtual bool startCreateFile(s32 *request, const char *path);                       /* +18 */
#ifdef VERSION_SCPS_15096
    virtual bool startOpen(s32 *request, const char *path, s32 flags, s32 rights, s32 finalSize, s32 onDisc);
#else
    virtual bool startOpen(s32 *request, const char *path, s32 flags, s32 rights, s32 partStart, s32 partEnd,
                           s32 finalSize, s32 onDisc);                                  /* +1C */
#endif
    virtual bool startClose(s32 *request, s32 file);                                    /* +20 */
    virtual bool startSeek(s32 *request, s32 file, s32 offset, s32 origin);             /* +24 */
    virtual bool startRead(s32 *request, s32 file, void *target, s32 size, s32 toIop); /* +28 */
    virtual bool startWrite(s32 *request, s32 file, const void *data, s32 size, bool unused);       /* +2C */
    virtual bool startSetPaused(s32 *request, s32 file, s32 paused);                    /* +30 */
    virtual bool unknown_34(s32 request);                                               /* +34: sends command 5 */
    virtual bool getProgress(s32 request, s32 *bytes);                                  /* +38 */
    virtual s32 getResult(s32 request, s32 *result);                                   /* +3C */
    virtual bool finish(s32 request);                                                   /* +40 */

    s32 lastRequest;        /* 0x04: FileRequestKind */

    bool getInfo(s32 *request, const char *path, FileInfo *info, s32 onDisc)
    {
        bool started = startGetInfo(request, path, info, onDisc);
        if (started)
            lastRequest = FILE_REQUEST_GET_INFO;
        return started;
    }
    bool readFolder(s32 *request, const char *path, void *entries, s32 maxEntries, s32 maxNameBytes, s32 onDisc)
    {
        bool started = startReadFolder(request, path, entries, maxEntries, maxNameBytes, onDisc);
        if (started)
            lastRequest = FILE_REQUEST_READ_FOLDER;
        return started;
    }
#ifdef VERSION_SCPS_15096
    bool readFile(s32 *request, const char *path, void *target, s32 offset, s32 size, s32 onDisc)
    {
        bool started = startReadFile(request, path, target, offset, size, onDisc);
        if (started)
            lastRequest = FILE_REQUEST_READ_FILE;
        return started;
    }
    bool open(s32 *request, const char *path, s32 flags, s32 rights, s32 finalSize, s32 onDisc)
    {
        bool started = startOpen(request, path, flags, rights, finalSize, onDisc);
        if (started)
            lastRequest = FILE_REQUEST_OPEN;
        return started;
    }
#else
    bool readFile(s32 *request, const char *path, void *target, s32 offset, s32 size, u8 toIop, s32 onDisc)
    {
        bool started = startReadFile(request, path, target, offset, size, toIop, onDisc);
        if (started)
            lastRequest = FILE_REQUEST_READ_FILE;
        return started;
    }
    bool open(s32 *request, const char *path, s32 flags, s32 rights, s32 partStart, s32 partEnd, s32 finalSize, s32 onDisc)
    {
        bool started = startOpen(request, path, flags, rights, partStart, partEnd, finalSize, onDisc);
        if (started)
            lastRequest = FILE_REQUEST_OPEN;
        return started;
    }
#endif
    bool writeFile(s32 *request, const char *path, const void *data, s32 offset, s32 size)
    {
        bool started = startWriteFile(request, path, data, offset, size);
        if (started)
            lastRequest = FILE_REQUEST_WRITE_FILE;
        return started;
    }
    bool createFile(s32 *request, const char *path)
    {
        bool started = startCreateFile(request, path);
        if (started)
            lastRequest = FILE_REQUEST_CREATE_FILE;
        return started;
    }
    bool close(s32 *request, s32 file)
    {
        bool started = startClose(request, file);
        if (started)
            lastRequest = FILE_REQUEST_CLOSE;
        return started;
    }
    bool seek(s32 *request, s32 file, s32 offset, s32 origin)
    {
        bool started = startSeek(request, file, offset, origin);
        if (started)
            lastRequest = FILE_REQUEST_SEEK;
        return started;
    }
    bool read(s32 *request, s32 file, void *target, s32 size, s32 toIop)
    {
        bool started = startRead(request, file, target, size, toIop);
        if (started)
            lastRequest = FILE_REQUEST_READ;
        return started;
    }
    bool write(s32 *request, s32 file, const void *data, s32 size, bool unused)
    {
        bool started = startWrite(request, file, data, size, unused);
        if (started)
            lastRequest = FILE_REQUEST_WRITE;
        return started;
    }
    bool setPaused(s32 *request, s32 file, s32 paused)
    {
        bool started = startSetPaused(request, file, paused);
        if (started)
            lastRequest = FILE_REQUEST_SET_PAUSED;
        return started;
    }
    bool release(s32 request)
    {
        bool released = finish(request);
        if (released)
            lastRequest = FILE_REQUEST_NONE;
        return released;
    }
};

/* Told about the progress when a file is copied to the cache. Nothing in the game sets one. */
struct FileCacheListener {
    virtual void onBegin(const char *path, const FileInfo *info);
    virtual void onProgress(s32 bytes, s32 size);
    virtual void onError(const char *step, s32 error);      /* step: "ioctl2", "open", "read", "write" */
    virtual void onEnd();
};

/* A path in three parts that lie behind each other in memory: device, folder, and the name of the file. The last byte is
 * cleared before writing; when it is set afterwards the path was too long. */
struct FilePath {
    char *path;             /* 0x00: the whole path; 0 as long as no device is set */
    char *name;             /* 0x04: where the name of a file goes, behind the folder */
    char device[0x40];      /* 0x08: "host0:", at the end of the 64 bytes */
    char folder[0x100];     /* 0x48 */
};

struct FileSystem {
    b8 ready;               /* 0x000: reader, device and folder for reading are set; the file system itself never asks */
    FileControl *reader;    /* 0x004 */
    FileControl *writer;    /* 0x008 */
    FileControl *cache;     /* 0x00C: 0 = no cache */
    FileCacheListener *listener;        /* 0x010 */
    FilePath readPath;      /* 0x014 */
    FilePath writePath;     /* 0x15C */
    FilePath cachePath;     /* 0x2A4 */
    b8 cacheUpdated;        /* 0x3EC: cacheFile may copy new files to the cache; 1 from the beginning */
    b8 discBeside;          /* 0x3ED: the usual files are on another device, the big ones on the disc: ...OnDisc differs */

    FileSystem();
    void cacheFile();

    /* The same as the functions with these names below. open: for writing if finalSize is not 0, else the whole file. */
    bool getInfo(s32 *request, const char *path, FileInfo *info);
    bool open(s32 *request, const char *path, s32 flags, s32 rights, s32 finalSize);
    bool getResult(s32 request, s32 *result);

    /* The same object as fileSystem(), in the form that the game was written in. */
    static FileSystem &instance()
    {
        static FileSystem files;
        return files;
    }
};

/* The structures of the queue of FileControl_default. */

struct FileRequestFlags {
    u8 topOfProgress : 1;
    volatile u8 command : 6;            /* FileCommandKind */
    volatile u8 done : 1;

    void setCommand(s32 kind) { command = kind; }
    void setDone(bool isDone) { done = isDone; }
};

/* A request that is on its way. The second processor answers with its address and number. The answer comes in an interrupt,
 * so what it changes is volatile. */
struct FileRequest {
    enum { MAGIC = 0x46434644 };        /* "DFCF" */

    s32 magic;              /* 0x0 */
    s32 number;             /* 0x4: 0 = free */
    union {
        s32 state;                      /* 0x8: progress and flags in one number; negative when the request is done */
        volatile u32 progress : 25;     /* 0x8: bytes read so far */
        struct {
            u8 bytesOfProgress[3];
            FileRequestFlags flags;     /* 0xB */
        };
    };
    volatile s32 result;    /* 0xC */
};

/* The kind of a command for file3.irx. */
enum FileCommandKind {
    FILE_COMMAND_OPEN = 3,
    FILE_COMMAND_CLOSE = 4,
    FILE_COMMAND_5 = 5,
    FILE_COMMAND_SEEK = 6,
    FILE_COMMAND_READ = 7,
    FILE_COMMAND_WRITE = 8,
    FILE_COMMAND_GET_INFO = 9,
    FILE_COMMAND_READ_FOLDER = 10,
    FILE_COMMAND_READ_FILE = 11,
    FILE_COMMAND_SET_PAUSED = 13
};

enum { FILE_REQUESTS = 16 };

/*
 * The usual control. It writes commands into a ring in its memory, which goes to a ring of the same size on the second
 * processor; that one answers with an interrupt (onAnswer). Files that are opened for writing are an exception: they are
 * handled at once with the calls of the SDK.
 */
struct FileControl_default {
    const void *vtable;     /* 0x00: that of a FileControl */
    s32 lastRequest;        /* 0x04 */
    s32 iopRing;            /* 0x08: address of the ring on the second processor */
    u8 *begin;              /* 0x0C: the ring "command_buffer", 0x2000 bytes */
    u8 *end;                /* 0x10 */
    u8 *write;              /* 0x14: where the next command goes */
    u8 *sent;               /* 0x18: the commands before it are sent */
    u8 *sending;            /* 0x1C: becomes sent when the transfer is over */
    u8 *done;               /* 0x20: the second processor has worked on the commands before it */
    s32 sifCommand;         /* 0x24: number of the SIF command */
    s32 transfer;           /* 0x28: the running transfer; 0 = none so far */
    u8 allOnDisc;           /* 0x2C: every path is one of the archive on the disc */
    s32 used;               /* 0x30: requests in use; nothing reads it, and a request that could not be sent stays counted */
    FileRequest requests[FILE_REQUESTS];    /* 0x34 */

    volatile s32 &resultOf(s32 request) { return requests[request].result; }

    /* Connects with file3.irx, once after that module was started (file_control.cpp). */
    bool initializeSifCmd(int answerCommand, int ringCommand, int ringSize, int unknown);
} __attribute__((aligned(64)));

/* Two tags around a number that no other file has. No other part of the game uses the class. */
struct FileId {
    enum { HEAD = 0x48444946, TAIL = 0x54444946 };

    s32 head;               /* 0x04, behind the table of virtual functions: "FIDH" in memory */
    s32 number;             /* 0x08 */
    void *unknown_0C;       /* 0x0C: 0 */
    s32 unknown_10;         /* 0x10: -1 */
    s32 unknown_14;         /* 0x14 */
    s32 tail;               /* 0x18: "FIDT" in memory */

    FileId();
    virtual ~FileId();
};

/* One of the .irx files, the programs of the second processor. */
struct IopModule {
    const char *name;       /* 0x0 */
    void *image;            /* 0x4 */
    s32 size;               /* 0x8: bytes */
};

extern "C" {
#endif

extern FileSystem theFileSystem;
extern s8 theFileSystemExists;
void FileSystem_construct(FileSystem *files);      /* the constructor of FileSystem */

/* Where files are read and written. Called once at the start of the program. */
s32 FileSystem_setReadDevice(FileSystem *files, const char *device);
s32 FileSystem_setReadFolder(FileSystem *files, const char *folder);
s32 FileSystem_setWriteDevice(FileSystem *files, const char *device);
s32 FileSystem_setWriteFolder(FileSystem *files, const char *folder);
b8 FileSystem_setCacheDevice(FileSystem *files, const char *device);
b8 FileSystem_setCacheFolder(FileSystem *files, const char *folder);

/* Copies a file to the cache if there is one. The start of the program calls it for debug.sdb, probably
 * the names of the functions for the reports of crashes. */
s32 FileSystem_cache(FileSystem *files, const char *path);

/* Sends what waits in the queue; called once for each frame. */
u8 FileSystem_update(FileSystem *files);

/* True when the request is done; block: waits until then. unused is 0 everywhere. */
b8 FileSystem_wait(FileSystem *files, s32 request, u8 block, s32 unused);
/* The result: a file (open), a number of bytes or entries (read, write, readFolder), a place (seek); below 0 is an error. False
 * as long as the request is not done. */
u8 FileSystem_getResult(FileSystem *files, s32 request, s32 *result);
/* How many bytes a finished FileSystem_read has moved. Nobody calls it. */
b8 FileSystem_getProgress(FileSystem *files, s32 request, s32 *bytes);
/* Makes the request free for others. */
b8 FileSystem_release(FileSystem *files, s32 request);
/* Sends command 5 for a running request; nobody calls it. */
b8 FileSystem_cancel(FileSystem *files, s32 request);

/*
 * The requests. The forms with OnDisc are for the big files that are always on the disc (demos, music, pictures). Nobody calls
 * those of getInfo and readFolder.
 * toIop: target is an address of the second processor (sound data).
 */
b8 FileSystem_getInfo(FileSystem *files, s32 *request, const char *path, FileInfo *info);
b8 FileSystem_getInfoOnDisc(FileSystem *files, s32 *request, const char *path, FileInfo *info);
/* The files and folders in a folder: up to maxEntries FileInfo of which only the kind (0x1000 folder, 0x2000 file) is certain
 * to be set, then as many addresses of names, then the names, at most maxNameBytes. The result is their number. The game calls
 * it with 64 and 1024. */
b8 FileSystem_readFolder(FileSystem *files, s32 *request, const char *path, void *entries, s32 maxEntries, s32 maxNameBytes);
b8 FileSystem_readFolderOnDisc(FileSystem *files, s32 *request, const char *path, void *entries, s32 maxEntries,
                               s32 maxNameBytes);
/* Opens, reads size bytes from offset on, and closes. */
#ifdef VERSION_SCPS_15096
b8 FileSystem_readFile(FileSystem *files, s32 *request, const char *path, void *target, s32 offset, s32 size);
b8 FileSystem_readFileOnDisc(FileSystem *files, s32 *request, const char *path, void *target, s32 offset, s32 size);
#else
b8 FileSystem_readFile(FileSystem *files, s32 *request, const char *path, void *target, s32 offset, s32 size, u8 toIop);
b8 FileSystem_readFileOnDisc(FileSystem *files, s32 *request, const char *path, void *target, s32 offset, s32 size, u8 toIop);
#endif
/*
 * These two are done at once, and *request is not the number of a request: it is the result (bytes, or a file that is closed
 * again; below 0 an error) with the mark FILE_OF_WRITER. So there is nothing to wait for or to release. Nobody calls them.
 */
/* Writes size bytes into a file that exists. */
b8 FileSystem_writeFile(FileSystem *files, s32 *request, const char *path, const void *data, s32 offset, s32 size);
/* Makes an empty file, or empties one. */
b8 FileSystem_createFile(FileSystem *files, s32 *request, const char *path);
/*
 * Opens a file; flags are FileOpenFlags, rights are those of a new file (the game passes 0666 for reading, 0777 for writing).
 * A finalSize that is not 0 opens the file in the folder for writing. The number itself is not used.
 * partStart and partEnd: the file shall be only this part of the real one, from the first byte up to the one before partEnd
 * (the European version uses it for sounds inside of stream.bin); both 0: the whole file. With a partEnd of 0
 * partStart can be the address of a table of parts on the second processor (demos with several languages use it).
 */
#ifdef VERSION_SCPS_15096
b8 FileSystem_open(FileSystem *files, s32 *request, const char *path, s32 flags, s32 rights, s32 finalSize);
b8 FileSystem_openOnDisc(FileSystem *files, s32 *request, const char *path, s32 flags, s32 rights);
#else
b8 FileSystem_open(FileSystem *files, s32 *request, const char *path, s32 flags, s32 rights, s32 finalSize, s32 partStart,
                   s32 partEnd);
b8 FileSystem_openOnDisc(FileSystem *files, s32 *request, const char *path, s32 flags, s32 rights, s32 partStart, s32 partEnd);
#endif
b8 FileSystem_close(FileSystem *files, s32 *request, s32 file);
/* origin: 0 from the beginning, 1 from the present place, 2 from the end. Only FileReader_seekFile uses it, which nobody
 * calls. */
u8 FileSystem_seek(FileSystem *files, s32 *request, s32 file, s32 offset, s32 origin);
u8 FileSystem_read(FileSystem *files, s32 *request, s32 file, void *target, s32 size, u8 toIop);
b8 FileSystem_write(FileSystem *files, s32 *request, s32 file, const void *data, s32 size, b8 unused);
/* 1 while a stream of sound that reads from this file is paused, 0 before it goes on. */
u8 FileSystem_setPaused(FileSystem *files, s32 *request, s32 file, s32 paused);

/* Writes a number as eight hexadecimal digits and a 0; returns 8. */
s32 formatHex32(char *text, u32 value);

/* The .irx files. iopModules_loadAll reads them from this folder before the second processor starts anew, but only if the
 * program was started by the "elfloader" of the development. iopModules_start gives the arguments to one of them. */
s32 iopModules_loadAll(const char *folder);
s32 iopModules_start(const char *name, s32 argumentsSize, const char *arguments);
/* The end of the program: starts the one on the disc, or calls restart if it is not 0. Does nothing if the program was started
 * by the debugger. */
s32 program_exit(void (*restart)(s32));

#ifdef __cplusplus
}

inline bool FileSystem::getInfo(s32 *request, const char *path, FileInfo *info)
{
    return FileSystem_getInfo(this, request, path, info);
}

inline bool FileSystem::open(s32 *request, const char *path, s32 flags, s32 rights, s32 finalSize)
{
#ifdef VERSION_SCPS_15096
    return FileSystem_open(this, request, path, flags, rights, finalSize);
#else
    return FileSystem_open(this, request, path, flags, rights, finalSize, 0, 0);
#endif
}

inline bool FileSystem::getResult(s32 request, s32 *result)
{
    return FileSystem_getResult(this, request, result);
}
#endif

/* The file system of the game. It is made on the first use. */
static inline FileSystem *fileSystem(void)
{
    if (!theFileSystemExists) {
        FileSystem_construct(&theFileSystem);
        theFileSystemExists = 1;
    }
    return &theFileSystem;
}

#endif
