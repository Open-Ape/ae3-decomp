/*
 * The file system: the programs of the second processor (.irx files), the class FileSystem that every access to a file goes
 * through, and FileControl_default, which sends its requests to file3.irx on the second processor. The other half of
 * FileControl_default, the start of the connection, is in file_control.
 */
#include "game/files/file_system.h"
#include "game/system/dlmalloc_heap.h"
#include "game/system/memory_manager.h"
#include "game/system/region.h"

/* The copy to the cache moves this many bytes at a time. */
enum { CACHE_BLOCK = 0x10000 };

/* The entries of iopModules that are loaded: all but ramfile.irx. */
enum { IOP_MODULES_LOADED = 19 };

/* The argument of sceSifSetDma. */
struct SifTransfer {
    const void *source;
    void *target;
    s32 size;
    s32 mode;
};

/* What sceDread writes: sceIoDirent of the SDK. The last 16 bytes are only room on the stack. */
struct FolderEntry {
    FileInfo info;          /* 0x000 */
    char name[0x100];       /* 0x040 */
    u8 unused[0x10];        /* 0x140 */
};

/* The time in sceIoStat, compared without its unused first byte. */
enum { FILE_TIME_BYTES = 7, CHANGE_MODIFIED = 0x20 };

/* A command in the ring. The length is a multiple of 16; a command of kind 0 fills the ring up to its end. */
struct FileCommand {
    u32 size;               /* 0x00: bytes with the head */
    s32 kind;               /* 0x04: FileCommandKind */
    s32 request;            /* 0x08: address of the FileRequest */
    s32 number;             /* 0x0C: that of the request; the answer has to have the same */
};

struct FileCommandNumbers : FileCommand {
    s32 values[4];          /* 0x10: file, offset, origin... */
};

struct FileCommandTransfer : FileCommand {
    s32 file;               /* 0x10 */
    void *address;          /* 0x14 */
    s32 bytes;              /* 0x18 */
    s32 inIop;              /* 0x1C: 1: address is one of the second processor */
};

struct FileCommandGetInfo : FileCommand {
    FileInfo *info;         /* 0x10 */
    s32 flags;              /* 0x14 */
    char path[1];           /* 0x18 */
};

struct FileCommandReadFolder : FileCommand {
    void *entries;          /* 0x10 */
    s32 maxEntries;         /* 0x14 */
    s32 maxNameBytes;       /* 0x18 */
    s32 flags;              /* 0x1C */
    char path[1];           /* 0x20 */
};

struct FileCommandOpen : FileCommand {
    s32 openFlags;          /* 0x10 */
#ifdef VERSION_SCPS_15096
    s32 rights;             /* 0x14 */
    s32 flags;              /* 0x18 */
    char path[4];           /* 0x1C */
#else
    s16 rights;             /* 0x14 */
    s16 flags;              /* 0x16 */
    s32 partStart;          /* 0x18 */
    s32 partEnd;           /* 0x1C */
    char path[1];           /* 0x20 */
#endif
};

struct FileCommandReadFile : FileCommand {
    void *target;           /* 0x10 */
    s32 offset;             /* 0x14 */
    s32 bytes;              /* 0x18 */
#ifdef VERSION_SCPS_15096
    s32 flags;              /* 0x1C */
#else
    s16 flags;              /* 0x1C */
    s16 toIop;              /* 0x1E */
#endif
    char path[1];           /* 0x20 */
};

/* In the flags of a command: the path is one of the archive on the disc. */
enum { COMMAND_ON_DISC = 4 };

/* The answer of the second processor, a packet of a SIF command. */
struct FileAnswerHead {
    s32 unknown_10;         /* 0x10 */
    s32 kind;               /* 0x14: FileCommandKind */
    FileRequest *request;   /* 0x18 */
    s32 number;             /* 0x1C */
    s32 value;              /* 0x20: the result, or the bytes of this part of a read */
    s32 ringPlace;          /* 0x24: the command in the ring of the second processor */
    s32 last;               /* 0x28: not 0: the request is done */
};

struct FileAnswer {
    u8 header[0x10];        /* 0x00: sceSifCmdHdr */
    FileAnswerHead head;    /* 0x10 */
    void *target;           /* 0x2C: for FILE_COMMAND_GET_INFO */
    u8 data[0x40];          /* 0x30: the FileInfo */
};

extern "C" {
extern const char *D_00635268;          /* where the program was started from: device, comma, path of the program there */
extern s32 D_0063F6E0;                  /* 0; probably a switch for a restart with arguments */
extern char D_00734070[];               /* the value of the register gp, see crt0.S */
extern const char D_006DB288[];         /* "error_" */
extern const char D_006DB290[];         /* "%s/%s" */
extern const char D_006DB298[];         /* "error/%s_%s" */
extern const char *D_0063526C;          /* second argument of the program, probably the name of the developer: the names of the
                                         * preferences file and of pictures of the screen have it too */
extern const char D_006DB2A8[];         /* "0123456789abcdef" */
extern const char D_006DB2C0[];         /* "cdrom0:\\UDNL.IRX;1 mc0:/elfIPL/ioprp.img" */
extern const char D_006DB2F0[];         /* "test" */
extern const char D_006DB2F8[];         /* "cdrom0:\\SCPS_000.00;1" */
extern const char D_006DB320[];         /* "void FileSystem::cacheFile()" */
extern const char D_006DB348[];         /* "tmp" */
extern const char D_006DB350[];         /* "ioctl2" */
extern const char D_006DB358[];         /* "open" */
extern const char D_006DB360[];         /* "read" */
extern const char D_006DB368[];         /* "write" */
extern s32 iopModules_count;
extern IopModule iopModules[];
extern u8 *iopModules_memory;
extern u8 *iopModules_memoryEnd;
extern u8 *iopModules_memory2;
extern void *iopModules_iopBuffer;
extern s32 FileId_lastNumber;
extern s32 FileRequest_lastNumber;
extern char fileControl_sifPacket[];

const char *errorFiles_getFolder();            /* the folder of the reports */

s32 snprintf(char *text, u32 size, const char *format, ...);
s32 strncmp(const char *a, const char *b, u32 size);
u32 strlen(const char *text);
char *strcpy(char *to, const char *from);
char *strchr(const char *text, s32 letter);
s32 strcmp(const char *a, const char *b);
s32 memcmp(const void *a, const void *b, u32 size);
/* Declared with a signed size, as the game did: so the copy of 64 bytes stays a call. */
s32 memcpy(void *to, void *from, s32 size);

void FlushCache(s32 mode);
void SyncDCache(void *first, void *last);
s32 DIntr();
s32 EIntr();
s32 LoadExecPS2(const char *path, s32 count, char **arguments);
s32 sceOpen(const char *path, s32 flags, ...);
s32 sceClose(s32 file);
s32 sceLseek(s32 file, s32 offset, s32 origin);
s32 sceRead(s32 file, void *target, s32 size);
s32 sceWrite(s32 file, const void *data, s32 size);
s32 sceIoctl2(s32 file, s32 request, const void *argument, u32 argumentSize, void *answer, u32 answerSize);
s32 sceRemove(const char *path);
s32 sceDopen(const char *path);
s32 sceDread(s32 folder, FolderEntry *entry);
s32 sceDclose(s32 folder);
s32 sceGetstat(const char *path, FileInfo *info);
s32 sceChstat(const char *path, const FileInfo *info, u32 what);
s32 sceMkdir(const char *path, s32 rights);
s32 sceSync(const char *device, s32 flag);
s32 sceCdInit(s32 mode);
s32 sceSifInitRpc(s32 mode);
s32 sceSifExitRpc();
s32 sceSifResetIop(const char *image, s32 mode);
s32 sceSifSyncIop();
void *sceSifAllocSysMemory(s32 type, s32 size, void *address);
s32 sceSifFreeSysMemory(void *address);
s32 sceSifSetDma(SifTransfer *transfers, s32 count);
s32 sceSifDmaStat(s32 transfer);
s32 sceSifLoadModule(const char *path, s32 argumentsSize, const char *arguments);
s32 sceSifLoadModuleBuffer(void *image, s32 argumentsSize, const char *arguments);
s32 sceSifSendCmd(s32 command, void *packet, s32 packetSize, void *source, s32 target, s32 size);

s32 iop_reset();
s32 iopModules_startImage(void *image, s32 size, s32 argumentsSize, const char *arguments);
b8 FileSystem_setDevice(FileSystem *self, FilePath *path, const char *device);
b8 FileSystem_setFolder(FileSystem *self, FilePath *path, const char *folder);
s32 FileControl_default_sendCommands(FileControl_default *self);
void FileRequest_begin(FileRequest *self);

static inline void closeFile(FileSystem *files, s32 *request, s32 file)
{
    FileSystem_close(files, request, file);
    FileSystem_wait(files, *request, 1, 0);
    FileSystem_release(files, *request);
}

static inline s32 fail(s32 folder, void *data)
{
    free(data);
    sceDclose(folder);
    return 0;
}

/*
 * Copies every file whose name begins with "error_" from the folder of the reports into the folder error/ of the file system,
 * as error/<D_0063526C>_<rest of the name>, and removes it from the first. A file that cannot be opened is left out; returns
 * 0 at the first one that cannot be read or written. Nothing in the finished game calls it.
 */
s32 fileSystem_moveErrorReports()
{
    FolderEntry entry;
    char path[0x100];
    s32 request, result;
    s32 folder = sceDopen(errorFiles_getFolder());
    if (folder < 0)
        return 0;
    FileSystem *files = fileSystem();
    while (sceDread(folder, &entry)) {
        if (strncmp(D_006DB288, entry.name, 6))
            continue;
        snprintf(path, sizeof(path), D_006DB290, errorFiles_getFolder(), entry.name);
        s32 source = sceOpen(path, FILE_READ);
        if (source < 0)
            continue;

        void *data = memalign(64, entry.info.size);
        if (sceRead(source, data, entry.info.size) != (s32)entry.info.size) {
            sceClose(source);
            return fail(folder, data);
        }
        sceClose(source);
        snprintf(path, sizeof(path), D_006DB298, D_0063526C, entry.name + 6);
        files->open(&request, path, FILE_READ | FILE_WRITE | FILE_CREATE | FILE_TRUNCATE, 0777, entry.info.size);
        FileSystem_wait(files, request, 1, 0);
        files->getResult(request, &result);
        FileSystem_release(files, request);
        s32 target = result;
        if (target < 0)
            return fail(folder, data);
        FileSystem_write(files, &request, target, data, entry.info.size, 0);
        FileSystem_wait(files, request, 1, 0);
        files->getResult(request, &result);
        FileSystem_release(files, request);
        if (result != (s32)entry.info.size) {
            closeFile(files, &request, target);
            return fail(folder, data);
        }
        closeFile(files, &request, target);
        free(data);
        snprintf(path, sizeof(path), D_006DB290, errorFiles_getFolder(), entry.name);
        sceRemove(path);
    }
    sceDclose(folder);
    return 1;
}

s32 formatHex32(char *text, u32 value)
{
    s32 i;

    for (i = 7; i >= 0; i--) {
        text[i] = D_006DB2A8[value & 0xF];
        value >>= 4;
    }
    text[8] = 0;
    return 8;
}

/*
 * Loads the files of all modules to iopModules_memory, which lies in front of the program, and writes their addresses and
 * sizes into the table. path is a buffer with the folder; the names are written behind it (pathSize is not looked at). With
 * useFileSystem 0 it reads with the calls of the SDK: when it is used, the file system does not work yet. Returns 0 if one
 * file is missing.
 */
s32 iopModules_load(char *path, s32 pathSize, u8 useFileSystem)
{
    FileInfo info;
    s32 infoRequest;
    s32 infoResult;
    s32 readRequest;
    s32 readResult;
    s32 inSecondPart;
    char *name;
    u8 *place;
    FileSystem *files;
    s32 i;
    s32 file;
    u32 aligned;
    IopModule *module;

    name = path + strlen(path);
    if (name[-1] != '/')
        *name++ = '/';
    FlushCache(0);
    inSecondPart = 0;
    place = iopModules_memory;
    files = &FileSystem::instance();
    for (i = 0; i < iopModules_count; i++) {
        module = &iopModules[i];
        strcpy(name, module->name);
        file = 0;
        if (useFileSystem) {
            if (!FileSystem_getInfo(files, &infoRequest, path, &info))
                return 0;
            FileSystem_wait(files, infoRequest, 1, 0);
            FileSystem_getResult(files, infoRequest, &infoResult);
            FileSystem_release(files, infoRequest);
            if (infoResult < 0)
                return 0;
            module->size = info.size;
        } else {
            file = sceOpen(path, FILE_READ);
            if (file < 0)
                return 0;
            module->size = sceLseek(file, 0, 2);
            sceLseek(file, 0, 0);
        }
        aligned = (iopModules[i].size + 0x7F) & ~0x7F;
        if (!inSecondPart && iopModules_memoryEnd < place + aligned) {
            inSecondPart = 1;
            place = iopModules_memory2;
        }
        module = &iopModules[i];
        module->image = place;
        if (useFileSystem) {
#ifdef VERSION_SCPS_15096
            if (!FileSystem_readFile(files, &readRequest, path, place, 0, module->size)) {
                module->image = 0;
                module->size = 0;
                return 0;
            }
#else
            if (!FileSystem_readFile(files, &readRequest, path, place, 0, module->size, 0)) {
                module->image = 0;
                module->size = 0;
                return 0;
            }
#endif
            FileSystem_wait(files, readRequest, 1, 0);
            FileSystem_getResult(files, readRequest, &readResult);
            FileSystem_release(files, readRequest);
            if (readResult < 0) {
                module->image = 0;
                module->size = 0;
                return 0;
            }
        } else {
            if (sceRead(file, place, module->size) != module->size) {
                module->image = 0;
                module->size = 0;
                sceClose(file);
                return 0;
            }
            sceClose(file);
        }
        place += aligned;
    }
    return 1;
}

/*
 * One of the first steps of the start of the program: loads the .irx files from the given folder on the device of the program
 * (the text of D_00635268 up to the comma), as long as the second processor still has the modules of the loader, and then
 * starts that processor anew. Does nothing if the program was not started by the elfloader. Returns 0 if there is no comma or
 * the path is too long; that a file is missing it does not tell.
 */
s32 iopModules_loadAll(const char *folder)
{
    char path[1024];
    char *to;
    const char *from;
    u8 letter;
    s32 fits;

    if (game_startSource != START_FROM_LOADER)
        return 1;
    path[1023] = 0;
    from = D_00635268;
    to = path;
    while (*from != 0 && *from != ',') {
        *to++ = *from++;
        if (path[1023])
            return 0;
    }
    if (*from == 0)
        return 0;
    *to++ = ',';
    if (path[1023])
        return 0;
    from = folder;
    if (*from != '/')
        *to++ = '/';
    while ((letter = *from) != 0) {
        *to++ = letter;
        from++;
        fits = 0;
        if (path[1023])
            goto out;
    }
    *to = 0;
    sceSifInitRpc(0);
    iopModules_count = IOP_MODULES_LOADED;
    iopModules_load(path, sizeof(path), false);
    iop_reset();
    fits = 1;
out:
    return fits;
}

/* Starts the second processor anew with a system image from the memory card, and waits until it runs. */
s32 iop_reset()
{
    sceCdInit(0);
    sceSifExitRpc();
    while (!sceSifResetIop(D_006DB2C0, 0))
        ;
    while (!sceSifSyncIop())
        ;
    return 1;
}

/* Called in the start of the program with the folder of the modules, when they are all started. There is nothing to do. */
s32 iopModules_free()
{
    return 1;
}

static inline s32 startedBy()
{
    return game_startSource;
}

/*
 * The last call when the game ends (with restart = 0: starts the program SCPS_000.00 of the disc). A function that is given is
 * called instead. Does nothing if the program was started by the debugger. In the branch with the arguments ("test", the
 * function and the value for gp) the call that would use them is missing.
 */
s32 program_exit(void (*restart)(s32))
{
    const char *arguments[3];
    char address[16];
    char gp[16];

    if (startedBy() == START_FROM_LOADER || startedBy() == START_FROM_DISC) {
        sceSifExitRpc();
        if (restart != 0) {
            if (D_0063F6E0 != 0) {
                formatHex32(address, (u32)restart);
                formatHex32(gp, (u32)D_00734070);
                arguments[0] = D_006DB2F0;
                arguments[1] = address;
                arguments[2] = gp;
            } else {
                restart(0);
            }
        } else {
            sceCdInit(5);
            LoadExecPS2(D_006DB2F8, 0, 0);
        }
    }
    return 1;
}

/*
 * Starts a module whose file lies in memory: copies it to the second processor and starts it there. The first call reserves
 * memory for the largest module there. Below it 128 KB stay free, so that small blocks find a place.
 */
s32 iopModules_startImage(void *image, s32 size, s32 argumentsSize, const char *arguments)
{
    SifTransfer transfer;
    s32 number;

    if (iopModules_iopBuffer == 0) {
        void *below;
        s32 largest = 0;
        s32 i;

        for (i = 0; i < iopModules_count; i++) {
            if (largest < iopModules[i].size)
                largest = iopModules[i].size;
        }
        below = sceSifAllocSysMemory(1, 0x20000, 0);
        iopModules_iopBuffer = sceSifAllocSysMemory(1, largest, 0);
        sceSifFreeSysMemory(below);
    }
    transfer.source = image;
    transfer.target = iopModules_iopBuffer;
    transfer.size = (size + 15) / 16 * 16;
    transfer.mode = 0;
    FlushCache(0);
    while (!(number = sceSifSetDma(&transfer, 1)))
        ;
    while (sceSifDmaStat(number) >= 0)
        ;
    return sceSifLoadModuleBuffer(iopModules_iopBuffer, argumentsSize, arguments);
}

/* Starts a module. name is a path with a device, or the name of one of the loaded files. arguments: texts that end with 0, one
 * behind the other. Returns the number of the module, below 0 is an error. */
s32 iopModules_start(const char *name, s32 argumentsSize, const char *arguments)
{
    s32 result = -1;
    s32 i;

    if (strchr(name, ':')) {
        result = sceSifLoadModule(name, argumentsSize, arguments);
    } else {
        for (i = 0; i < iopModules_count; i++) {
            IopModule *module = &iopModules[i];
            if (strcmp(name, module->name) == 0) {
                result = iopModules_startImage(module->image, module->size, argumentsSize, arguments);
                break;
            }
        }
    }
    return result;
}

/* Returns 0xC8000, an address in front of the program, and a size of 32 KB. Nobody calls it; probably memory that was left
 * for others beside the modules. */
s32 iopModules_getLowMemory(s32 *size)
{
    *size = 0x8000;
    return 0xC8000;
}

/* Called after each change of a device or folder. */
b8 FileSystem_updateReady(FileSystem *self)
{
    return self->ready = (self->reader && self->readPath.path && self->readPath.name);
}

/* The path without its device and without one '/' behind that. */
const char *FileSystem_skipDevice(FileSystem *self, const char *path)
{
    const char *rest = path;

    while (*rest != 0 && *rest != ':')
        rest++;
    rest = *rest ? rest + 1 : path;
    return rest + (*rest == '/');
}

/*
 * The next two write the name of a file, a path without device, behind a folder. Several '/' in a row become one. They return
 * 0 if the path is too long.
 */

/* Makes the path of a file for writing and returns it. */
const char *FileSystem_setWritePath(FileSystem *self, const char *name)
{
    self->writePath.folder[0xFF] = 0;
    char *to = self->writePath.name;
    s32 letter;
    while ((letter = (u8)*name) != 0) {
        if ((char)letter == '/') {
            *to++ = letter;
            name++;
            while (*name == '/')
                name++;
        } else {
            *to++ = *name++;
        }
        if (self->writePath.folder[0xFF])
            return 0;
    }
    *to = 0;
    return self->writePath.path;
}

/* Makes the path of a file for reading, and the one in the cache if there is a cache. Returns the path that the file is to be
 * read from: the cache is always preferred. */
const char *FileSystem_setReadPath(FileSystem *self, const char *name)
{
    {
        const char *from = name;
        char *to;

        self->readPath.folder[0xFF] = 0;
        to = self->readPath.name;
        while (*from != 0) {
            if (*from == '/') {
                *to++ = *from++;
                while (*from == '/')
                    from++;
            } else {
                *to++ = *from++;
            }
            if (self->readPath.folder[0xFF])
                return 0;
        }
        *to = 0;
    }
    if (self->cache != 0) {
        const char *from = name;
        char *to;
        u8 letter;

        self->cachePath.folder[0xFF] = 0;
        to = self->cachePath.name;
        while ((letter = *from) != 0) {
            if ((char)letter == '/') {
                *to++ = letter;
                from++;
                while (*from == '/')
                    from++;
            } else {
                *to++ = *from++;
            }
            if (self->cachePath.folder[0xFF])
                return 0;
        }
        *to = 0;
        return self->cachePath.path;
    }
    return self->readPath.path;
}

s32 FileSystem_setReadDevice(FileSystem *self, const char *device)
{
    s32 fits = FileSystem_setDevice(self, &self->readPath, device);
    FileSystem_updateReady(self);
    return fits;
}

s32 FileSystem_setReadFolder(FileSystem *self, const char *folder)
{
    s32 fits = FileSystem_setFolder(self, &self->readPath, folder);
    FileSystem_updateReady(self);
    return fits;
}

s32 FileSystem_setWriteDevice(FileSystem *self, const char *device)
{
    s32 fits = FileSystem_setDevice(self, &self->writePath, device);
    FileSystem_updateReady(self);
    return fits;
}

s32 FileSystem_setWriteFolder(FileSystem *self, const char *folder)
{
    s32 fits = FileSystem_setFolder(self, &self->writePath, folder);
    FileSystem_updateReady(self);
    return fits;
}

b8 FileSystem_setCacheDevice(FileSystem *self, const char *device)
{
    return FileSystem_setDevice(self, &self->cachePath, device);
}

b8 FileSystem_setCacheFolder(FileSystem *self, const char *folder)
{
    return FileSystem_setFolder(self, &self->cachePath, folder);
}

/* Writes the device from the end of its 64 bytes backwards, so that it ends where the folder begins. False if it is too
 * long. */
b8 FileSystem_setDevice(FileSystem *, FilePath *path, const char *device)
{
    s32 length;
    char *to;

    length = 0;
    while (*device != 0) {
        device++;
        length++;
    }
    path->device[0] = 0;
    to = path->folder;
    while (length != 0) {
        *--to = *--device;
        if (path->device[0] != 0)
            return 0;
        length--;
    }
    path->path = to;
    return 1;
}

/* Sets the folder, which has to end with '/': names of files go behind it. False if it is too long. */
b8 FileSystem_setFolder(FileSystem *, FilePath *path, const char *folder)
{
    char *to;
    u8 letter;

    path->folder[0xFF] = 0;
    to = path->folder;
    while ((letter = *folder) != 0) {
        *to = letter;
        folder++;
        if (path->folder[0xFF] != 0)
            return 0;
        to++;
    }
    *to = 0;
    path->name = to;
    return 1;
}

/* The control that files are read with. */
FileControl *FileSystem_getReader(FileSystem *self)
{
    return self->cache ? self->cache : self->reader;
}

/* The answers of the virtual functions pass through a variable. */
static inline bool wait(FileControl *control, s32 request, u8 block, s32 unused)
{
    bool done = control->wait(request, block, unused);
    return done;
}

static inline s32 getResult(FileControl *control, s32 request, s32 *result)
{
    return control->getResult(request, result);
}

static inline bool unknown_34(FileControl *control, s32 request)
{
    bool started = control->unknown_34(request);
    return started;
}

static inline bool getProgress(FileControl *control, s32 request, s32 *bytes)
{
    bool done = control->getProgress(request, bytes);
    return done;
}

/* Takes the result of a request that is done, and makes it free. */
static inline void takeResult(FileSystem *files, const s32 &request, s32 *result)
{
    getResult(files->reader, request, result);
    files->reader->release(request);
}

static inline void closeSource(FileSystem *files, s32 *request, s32 file)
{
    files->reader->close(request, file);
    wait(files->reader, *request, true, 0);
    files->reader->release(*request);
}

/*
 * Copies the file of readPath to cachePath if there is a cache and the file there is missing or has another time. Makes the
 * folders that are missing. Called before each reading; waits until everything is copied. The size is given to the file
 * system before writing (ioctl 0x7001, probably of the hard disk), and the copy gets the time of the original. A mistake of the
 * original: if the source cannot be opened, the listener gets the result of the ioctl in place of the error.
 */
void FileSystem::cacheFile()
{
    FileInfo info;
    FileInfo cachedInfo;
    FileInfo folderInfo;
    s32 request;
    s32 result;
    s32 source;
    char *slash;
    s32 folderIsNew;
    s32 target;
    void *buffer;
    s32 left;
    s32 bytes;
    char letter;

    if (!cacheUpdated)
        return;
    if (!cache)
        return;
    if (reader->getInfo(&request, readPath.path, &info, 0) != true)
        return;
    wait(reader, request, true, 0);
    takeResult(this, request, &result);
    if (result < 0)
        return;
    if (sceGetstat(cachePath.path, &cachedInfo) == 0) {
        if (memcmp(&info.modified[1], &cachedInfo.modified[1], FILE_TIME_BYTES) == 0)
            return;
    }
    slash = strchr(cachePath.folder, '/');
    if (!slash)
        return;
    slash++;
    folderIsNew = 0;
    while ((slash = strchr(slash, '/')) != 0) {
        letter = *slash;
        *slash = 0;
        if (folderIsNew) {
            result = sceMkdir(cachePath.path, 0777);
            if (result < 0) {
                *slash = letter;
                return;
            }
        } else {
            result = sceGetstat(cachePath.path, &folderInfo);
            if (result < 0) {
                folderIsNew = 1;
                result = sceMkdir(cachePath.path, 0777);
                if (result < 0) {
                    *slash = letter;
                    return;
                }
            } else if ((folderInfo.mode & 0xF000) != 0x1000) {
                return;
            }
        }
        *slash = letter;
        slash++;
    }
    target = sceOpen(cachePath.path, FILE_WRITE | FILE_CREATE | FILE_TRUNCATE, 0777);
    if (target < 0)
        return;
    buffer = MemoryManager_allocate(CACHE_BLOCK, D_006DB348, D_006DB320);
    if (!buffer) {
        sceClose(target);
        return;
    }
    if (listener)
        listener->onBegin(readPath.path, &info);
    result = sceIoctl2(target, 0x7001, &info.size, 4, 0, 0);
    if (result < 0) {
        MemoryManager_free(buffer);
        sceClose(target);
        if (listener)
            listener->onError(D_006DB350, result);
        return;
    }
#ifdef VERSION_SCPS_15096
    reader->open(&request, readPath.path, FILE_READ, 0777, 0, 0);
#else
    reader->open(&request, readPath.path, FILE_READ, 0777, 0, 0, 0, 0);
#endif
    wait(reader, request, true, 0);
    takeResult(this, request, &source);
    if (source < 0) {
        MemoryManager_free(buffer);
        sceClose(target);
        if (listener)
            listener->onError(D_006DB358, result);
        return;
    }
    FlushCache(0);
    left = info.size;
    while (left > 0) {
        bytes = left > CACHE_BLOCK ? CACHE_BLOCK : left;
        left -= bytes;
        reader->read(&request, source, buffer, bytes, false);
        wait(reader, request, true, 0);
        takeResult(this, request, &result);
        if (result != bytes) {
            closeSource(this, &request, source);
            MemoryManager_free(buffer);
            sceClose(target);
            if (listener)
                listener->onError(D_006DB360, result);
            return;
        }
        FlushCache(0);
        result = sceWrite(target, buffer, bytes);
        if (result != bytes) {
            closeSource(this, &request, source);
            MemoryManager_free(buffer);
            sceClose(target);
            if (listener)
                listener->onError(D_006DB368, result);
            return;
        }
        if (listener)
            listener->onProgress(info.size - left, info.size);
    }
    closeSource(this, &request, source);
    MemoryManager_free(buffer);
    sceClose(target);
    result = sceChstat(cachePath.path, &info, CHANGE_MODIFIED);
    {
        /* Only the device is left of the path. */
        char first = cachePath.folder[0];
        cachePath.folder[0] = 0;
        sceSync(cachePath.path, 0);
        cachePath.folder[0] = first;
    }
    if (listener)
        listener->onEnd();
}

u8 FileSystem_update(FileSystem *self)
{
    if (self->cache != 0)
        self->cache->update();
    return self->reader->update();
}

/* Which control a request or a file belongs to. */
static inline bool isOfWriter(s32 number)
{
    return (number & FILE_OF_WRITER) != 0;
}

static inline bool isOfReader(s32 number)
{
    return (number & FILE_OF_READER) != 0;
}

/* matching device: probably the debug version said something here. The empty loop that is left changes the order of the
 * code. */
#define FILE_TRACE() while (0) { }

b8 FileSystem_wait(FileSystem *self, s32 request, u8 block, s32 unused)
{
    if (request & (FILE_OF_WRITER | FILE_OF_READER)) {
        if (isOfWriter(request))
            return wait(self->writer, request & FILE_NUMBER_MASK, block, unused);
        if (isOfReader(request))
            return wait(self->reader, request & FILE_NUMBER_MASK, block, unused);
    }
    return wait(FileSystem_getReader(self), request, block, unused);
}

/* This one and readFolder never look into the cache. */
b8 FileSystem_getInfo(FileSystem *self, s32 *request, const char *path, FileInfo *info)
{
    FileSystem_setReadPath(self, FileSystem_skipDevice(self, path));
    bool started = self->reader->getInfo(request, self->readPath.path, info, 0);
    FILE_TRACE();
    *request |= FILE_OF_READER;
    return started;
}

b8 FileSystem_getInfoOnDisc(FileSystem *self, s32 *request, const char *path, FileInfo *info)
{
    if (!self->discBeside)
        return FileSystem_getInfo(self, request, path, info);
    FileSystem_setReadPath(self, FileSystem_skipDevice(self, path));
    bool started = self->reader->getInfo(request, self->readPath.name, info, 1);
    *request |= FILE_OF_READER;
    return started;
}

b8 FileSystem_readFolder(FileSystem *self, s32 *request, const char *path, void *entries, s32 maxEntries, s32 maxNameBytes)
{
    FileSystem_setReadPath(self, FileSystem_skipDevice(self, path));
    FlushCache(0);
    bool started = self->reader->readFolder(request, self->readPath.path, entries, maxEntries, maxNameBytes, 0);
    FILE_TRACE();
    *request |= FILE_OF_READER;
    return started;
}

b8 FileSystem_readFolderOnDisc(FileSystem *self, s32 *request, const char *path, void *entries, s32 maxEntries,
                               s32 maxNameBytes)
{
    if (!self->discBeside)
        return FileSystem_readFolder(self, request, path, entries, maxEntries, maxNameBytes);
    FileSystem_setReadPath(self, FileSystem_skipDevice(self, path));
    FlushCache(0);
    bool started = self->reader->readFolder(request, self->readPath.name, entries, maxEntries, maxNameBytes, 1);
    *request |= FILE_OF_READER;
    return started;
}

#ifdef VERSION_SCPS_15096
b8 FileSystem_readFile(FileSystem *self, s32 *request, const char *path, void *target, s32 offset, s32 size)
#else
b8 FileSystem_readFile(FileSystem *self, s32 *request, const char *path, void *target, s32 offset, s32 size, u8 toIop)
#endif
{
    path = FileSystem_setReadPath(self, FileSystem_skipDevice(self, path));
    self->cacheFile();
    FlushCache(0);
#ifdef VERSION_SCPS_15096
    return FileSystem_getReader(self)->readFile(request, path, target, offset, size, 0);
#else
    return FileSystem_getReader(self)->readFile(request, path, target, offset, size, toIop, 0);
#endif
}

#ifdef VERSION_SCPS_15096
b8 FileSystem_readFileOnDisc(FileSystem *self, s32 *request, const char *path, void *target, s32 offset, s32 size)
{
    if (!self->discBeside)
        return FileSystem_readFile(self, request, path, target, offset, size);
    FileSystem_setReadPath(self, FileSystem_skipDevice(self, path));
    self->cacheFile();
    FlushCache(0);
    return FileSystem_getReader(self)->readFile(request, self->readPath.name, target, offset, size, 1);
}
#else
b8 FileSystem_readFileOnDisc(FileSystem *self, s32 *request, const char *path, void *target, s32 offset, s32 size, u8 toIop)
{
    if (!self->discBeside)
        return FileSystem_readFile(self, request, path, target, offset, size, toIop);
    FileSystem_setReadPath(self, FileSystem_skipDevice(self, path));
    self->cacheFile();
    FlushCache(0);
    return FileSystem_getReader(self)->readFile(request, self->readPath.name, target, offset, size, toIop, 1);
}
#endif

b8 FileSystem_writeFile(FileSystem *self, s32 *request, const char *path, const void *data, s32 offset, s32 size)
{
    FileSystem_setWritePath(self, FileSystem_skipDevice(self, path));
    bool started = self->writer->writeFile(request, self->writePath.path, data, offset, size);
    FILE_TRACE();
    *request |= FILE_OF_WRITER;
    return started;
}

b8 FileSystem_createFile(FileSystem *self, s32 *request, const char *path)
{
    FileSystem_setWritePath(self, FileSystem_skipDevice(self, path));
    bool started = self->writer->createFile(request, self->writePath.path);
    FILE_TRACE();
    *request |= FILE_OF_WRITER;
    return started;
}

#ifdef VERSION_SCPS_15096
b8 FileSystem_open(FileSystem *self, s32 *request, const char *path, s32 flags, s32 rights, s32 finalSize)
{
    if (finalSize == 0) {
        path = FileSystem_setReadPath(self, FileSystem_skipDevice(self, path));
        self->cacheFile();
        return FileSystem_getReader(self)->open(request, path, flags, rights, 0, 0);
    }
    FileSystem_setWritePath(self, FileSystem_skipDevice(self, path));
    bool started = self->writer->open(request, self->writePath.path, flags, rights, finalSize, 0);
    *request |= FILE_OF_WRITER;
    return started;
}

b8 FileSystem_openOnDisc(FileSystem *self, s32 *request, const char *path, s32 flags, s32 rights)
{
    if (!self->discBeside)
        return FileSystem_open(self, request, path, flags, rights, 0);
    FileSystem_setReadPath(self, FileSystem_skipDevice(self, path));
    self->cacheFile();
    return FileSystem_getReader(self)->open(request, self->readPath.name, flags, rights, 0, 1);
}
#else
b8 FileSystem_open(FileSystem *self, s32 *request, const char *path, s32 flags, s32 rights, s32 finalSize, s32 partStart,
                   s32 partEnd)
{
    if (finalSize == 0) {
        path = FileSystem_setReadPath(self, FileSystem_skipDevice(self, path));
        self->cacheFile();
        return FileSystem_getReader(self)->open(request, path, flags, rights, partStart, partEnd, 0, 0);
    }
    FileSystem_setWritePath(self, FileSystem_skipDevice(self, path));
    bool started = self->writer->open(request, self->writePath.path, flags, rights, 0, 0, finalSize, 0);
    *request |= FILE_OF_WRITER;
    return started;
}

b8 FileSystem_openOnDisc(FileSystem *self, s32 *request, const char *path, s32 flags, s32 rights, s32 partStart, s32 partEnd)
{
    if (!self->discBeside)
        return FileSystem_open(self, request, path, flags, rights, 0, partStart, partEnd);
    FileSystem_setReadPath(self, FileSystem_skipDevice(self, path));
    self->cacheFile();
    return FileSystem_getReader(self)->open(request, self->readPath.name, flags, rights, partStart, partEnd, 0, 1);
}
#endif

/* The control gets the number with its mark; FileControl_default_close needs it. */
b8 FileSystem_close(FileSystem *self, s32 *request, s32 file)
{
    if (file & (FILE_OF_WRITER | FILE_OF_READER)) {
        if (isOfWriter(file)) {
            bool started = self->writer->close(request, file);
            *request |= FILE_OF_WRITER;
            return started;
        }
        if (isOfReader(file))
            return self->reader->close(request, file);
    }
    return FileSystem_getReader(self)->close(request, file);
}

u8 FileSystem_seek(FileSystem *self, s32 *request, s32 file, s32 offset, s32 origin)
{
    if ((file & (FILE_OF_WRITER | FILE_OF_READER)) && isOfReader(file))
        return self->reader->seek(request, file & FILE_NUMBER_MASK, offset, origin);
    return FileSystem_getReader(self)->seek(request, file, offset, origin);
}

u8 FileSystem_read(FileSystem *self, s32 *request, s32 file, void *target, s32 size, u8 toIop)
{
    FlushCache(0);
    if ((file & (FILE_OF_WRITER | FILE_OF_READER)) && isOfReader(file))
        return self->reader->read(request, file & FILE_NUMBER_MASK, target, size, toIop);
    return FileSystem_getReader(self)->read(request, file, target, size, toIop);
}

b8 FileSystem_write(FileSystem *self, s32 *request, s32 file, const void *data, s32 size, b8 unused)
{
    bool started = self->writer->write(request, file & FILE_NUMBER_MASK, data, size, unused);
    FILE_TRACE();
    *request |= FILE_OF_WRITER;
    return started;
}

u8 FileSystem_setPaused(FileSystem *self, s32 *request, s32 file, s32 paused)
{
    if ((file & (FILE_OF_WRITER | FILE_OF_READER)) && isOfReader(file))
        return self->reader->setPaused(request, file & FILE_NUMBER_MASK, paused);
    return FileSystem_getReader(self)->setPaused(request, file, paused);
}

/* Asks the device that has the request to end it early; nobody calls it. */
b8 FileSystem_cancel(FileSystem *self, s32 request)
{
    if (request & (FILE_OF_WRITER | FILE_OF_READER)) {
        if (isOfWriter(request))
            return unknown_34(self->writer, request & FILE_NUMBER_MASK);
        if (isOfReader(request))
            return unknown_34(self->reader, request & FILE_NUMBER_MASK);
    }
    return unknown_34(FileSystem_getReader(self), request);
}

b8 FileSystem_getProgress(FileSystem *self, s32 request, s32 *bytes)
{
    if (request & (FILE_OF_WRITER | FILE_OF_READER)) {
        if (isOfWriter(request))
            return getProgress(self->writer, request & FILE_NUMBER_MASK, bytes);
        if (isOfReader(request))
            return getProgress(self->reader, request & FILE_NUMBER_MASK, bytes);
    }
    return getProgress(FileSystem_getReader(self), request, bytes);
}

/* A file that was opened for writing gets the mark of the writer. */
u8 FileSystem_getResult(FileSystem *self, s32 request, s32 *result)
{
    u8 done;
    if (request & (FILE_OF_WRITER | FILE_OF_READER)) {
        if (isOfWriter(request)) {
            done = self->writer->getResult(request & FILE_NUMBER_MASK, result);
            if (self->writer->lastRequest == FILE_REQUEST_OPEN)
                *result |= FILE_OF_WRITER;
            return done;
        }
        if (isOfReader(request))
            return self->reader->getResult(request & FILE_NUMBER_MASK, result);
    }
    return FileSystem_getReader(self)->getResult(request, result);
}

b8 FileSystem_release(FileSystem *self, s32 request)
{
    if (request & (FILE_OF_WRITER | FILE_OF_READER)) {
        if (isOfWriter(request))
            return self->writer->release(request & FILE_NUMBER_MASK);
        if (isOfReader(request))
            return self->reader->release(request & FILE_NUMBER_MASK);
    }
    return FileSystem_getReader(self)->release(request);
}

s32 FileSystem_cache(FileSystem *self, const char *path)
{
    FileSystem_setReadPath(self, FileSystem_skipDevice(self, path));
    self->cacheFile();
    return 1;
}

}

static inline s32 nextFileNumber()
{
    if (++FileId_lastNumber == 0)
        FileId_lastNumber = 1;
    return FileId_lastNumber;
}

FileId::FileId()
{
    head = HEAD;
    unknown_0C = 0;
    unknown_10 = -1;
    tail = TAIL;
    number = nextFileNumber();
}

FileId::~FileId()
{
    tail = 0;
    number = 0;
    head = 0;
}

extern "C" {
/* Three functions that nobody calls; probably methods of FileId or of a class like it. */
s32 fileSystem_unusedReturnOne()
{
    return 1;
}

/* Always 0; nobody calls it, probably an empty method of a class of the file system. */
s32 fileSystem_unusedReturnZeroFirst()
{
    return 0;
}

/* Always 0; nobody calls it, probably an empty method of a class of the file system. */
s32 fileSystem_unusedReturnZeroSecond()
{
    return 0;
}

/*
 * Takes size bytes of the ring for a command; 0 if there is no room. The caller has switched the interrupts off. A command
 * is never split: if it does not fit before the end, a command without a kind fills the rest. Bytes that are not sent yet
 * and those that the second processor has not worked on yet are not free.
 */
u8 *FileControl_default_reserve(FileControl_default *self, u32 size)
{
    u8 *place = self->write;
    u8 *end = self->end;
    u8 *next = place + size;
    FileCommand *filler;

    if (next >= end) {
        if (place < self->sent || place < self->done)
            return 0;
        filler = (FileCommand *)place;
        filler->size = end - place;
        filler->kind = 0;
        filler->request = 0;
        filler->number = 0;
        SyncDCache(place, end - 1);
        place = self->begin;
        next = place + size;
    }
    if (place < self->sent && next >= self->sent)
        return 0;
    if (place < self->done && next >= self->done)
        return 0;
    self->write = next;
    return place;
}

/* The index of a free request, or -1. */
s32 FileControl_default_takeRequest(FileControl_default *self)
{
    for (s32 i = 0; i < FILE_REQUESTS; ++i) {
        if (self->requests[i].number == 0) {
            self->used++;
            return i;
        }
    }
    return -1;
}

b8 FileControl_default_freeRequest(FileControl_default *self, u32 index)
{
    FileRequest *request = &self->requests[index];
    if (index < FILE_REQUESTS) {
        /* matching device: request is not used further, but it sets the order in which the address is calculated. */
        request->magic = 0;
        self->requests[index].number = 0;
        self->requests[index].progress = 0;
        self->requests[index].flags.command = 0;
        self->requests[index].flags.done = 0;
        self->requests[index].result = 0;
        self->used--;
        return 1;
    }
    return 0;
}

/*
 * The functions named send... write a command into the ring and return 0 if there is no room. They do not start the transfer:
 * update and wait do. flags is COMMAND_ON_DISC or 0.
 */
s32 FileControl_default_sendGetInfo(FileControl_default *self, FileRequest *request, const char *path, FileInfo *info,
                                    s32 flags)
{
    u32 size = (strlen(path) + 0x28) & ~0xF;
    s32 interrupts = DIntr();
    FileCommandGetInfo *command = (FileCommandGetInfo *)FileControl_default_reserve(self, size);
    if (command == 0) {
        if (interrupts)
            EIntr();
        return 0;
    }
    FileRequest_begin(request);
    request->flags.command = FILE_COMMAND_GET_INFO;
    command->size = size;
    command->kind = FILE_COMMAND_GET_INFO;
    command->request = (s32)request;
    {
        s32 sentFlags = self->allOnDisc ? flags | COMMAND_ON_DISC : flags;
        s32 number = request->number;
        command->info = info;
        command->number = number;
        command->flags = sentFlags;
    }
    strcpy(command->path, path);
    SyncDCache(command, (u8 *)command + size - 1);
    if (interrupts)
        EIntr();
    return 1;
}

s32 FileControl_default_sendReadFolder(FileControl_default *self, FileRequest *request, const char *path, void *entries,
                                       s32 maxEntries, s32 maxNameBytes, s32 flags)
{
    u32 size = (strlen(path) + 0x30) & ~0xF;
    s32 interrupts = DIntr();
    FileCommandReadFolder *command = (FileCommandReadFolder *)FileControl_default_reserve(self, size);
    if (command == 0) {
        if (interrupts)
            EIntr();
        return 0;
    }
    FileRequest_begin(request);
    request->flags.command = FILE_COMMAND_READ_FOLDER;
    command->size = size;
    command->kind = FILE_COMMAND_READ_FOLDER;
    command->request = (s32)request;
    if (self->allOnDisc)
        flags |= COMMAND_ON_DISC;
    command->number = request->number;
    command->entries = entries;
    command->maxEntries = maxEntries;
    command->maxNameBytes = maxNameBytes;
    command->flags = flags;
    strcpy(command->path, path);
    SyncDCache(command, (u8 *)command + size - 1);
    if (interrupts)
        EIntr();
    return 1;
}

#ifdef VERSION_SCPS_15096
s32 FileControl_default_sendOpen(FileControl_default *self, FileRequest *request, const char *path, s32 openFlags, s32 rights,
                                 s32 flags)
{
    u32 size = (strlen(path) + 0x2C) & ~0xF;
    s32 interrupts = DIntr();
    FileCommandOpen *command = (FileCommandOpen *)FileControl_default_reserve(self, size);
    if (command == 0) {
        if (interrupts)
            EIntr();
        return 0;
    }
    FileRequest_begin(request);
    request->flags.command = FILE_COMMAND_OPEN;
    command->size = size;
    command->kind = FILE_COMMAND_OPEN;
    command->request = (s32)request;
    if (self->allOnDisc)
        flags |= COMMAND_ON_DISC;
    command->number = request->number;
    command->openFlags = openFlags;
    command->rights = rights;
    command->flags = flags;
    strcpy(command->path, path);
    SyncDCache(command, (u8 *)command + size - 1);
    if (interrupts)
        EIntr();
    return 1;
}
#else
s32 FileControl_default_sendOpen(FileControl_default *self, FileRequest *request, const char *path, s32 openFlags, s32 rights,
                                 s32 partStart, s32 partEnd, s32 flags)
{
    u32 size = (strlen(path) + 0x30) & ~0xF;
    /* matching device: register by name, as those below. */
    register s32 interrupts asm("s5") = DIntr();
    FileCommandOpen *command = (FileCommandOpen *)FileControl_default_reserve(self, size);
    if (command == 0) {
        if (interrupts)
            EIntr();
        return 0;
    }
    FileRequest_begin(request);
    /* matching device: this is command->flags = self->allOnDisc ? flags | COMMAND_ON_DISC : flags, with the registers and the
     * order of retail. */
    register u32 sentFlags asm("t4") = flags | COMMAND_ON_DISC;
    register s16 *field asm("t5") = &command->flags;
    request->flags.command = FILE_COMMAND_OPEN;
    command->size = size;
    *(volatile s32 *)&command->kind = FILE_COMMAND_OPEN;
    command->request = (s32)request;
    *(volatile s16 *)&command->rights = rights;
    s32 number = request->number;
    register u32 allOnDisc asm("t6") = self->allOnDisc;
    *(volatile s32 *)&command->number = number;
    *(volatile s32 *)&command->openFlags = openFlags;
    if (!allOnDisc) {
        sentFlags = flags;
        asm("" : "+r"(sentFlags) : "r"(field));
    }
    asm("" : "+r"(field) : "r"(number));
    *field = sentFlags;
    command->partStart = partStart;
    command->partEnd = partEnd;
    strcpy(command->path, path);
    SyncDCache(command, (u8 *)command + size - 1);
    if (interrupts)
        EIntr();
    return 1;
}
#endif

s32 FileControl_default_sendClose(FileControl_default *self, FileRequest *request, s32 file)
{
    s32 interrupts = DIntr();
    FileCommandNumbers *command = (FileCommandNumbers *)FileControl_default_reserve(self, sizeof(FileCommandNumbers));
    if (!command) {
        if (interrupts)
            EIntr();
        return 0;
    }
    FileRequest_begin(request);
    request->flags.command = FILE_COMMAND_CLOSE;
    command->size = sizeof(FileCommandNumbers);
    command->kind = FILE_COMMAND_CLOSE;
    command->request = (s32)request;
    command->number = request->number;
    command->values[0] = file;
    SyncDCache(command, (u8 *)command + sizeof(FileCommandNumbers) - 1);
    if (interrupts)
        EIntr();
    return 1;
}

/* Command 5 names only a request that is already used, no file. Probably it ends that request early. */
s32 FileControl_default_sendCancel(FileControl_default *self, FileRequest *request)
{
    s32 interrupts = DIntr();
    FileCommandNumbers *command = (FileCommandNumbers *)FileControl_default_reserve(self, sizeof(FileCommandNumbers));
    if (!command) {
        if (interrupts)
            EIntr();
        return 0;
    }
    request->flags.command = FILE_COMMAND_5;
    command->size = sizeof(FileCommandNumbers);
    command->kind = FILE_COMMAND_5;
    command->request = (s32)request;
    command->number = request->number;
    SyncDCache(command, (u8 *)command + sizeof(FileCommandNumbers) - 1);
    if (interrupts)
        EIntr();
    return 1;
}

s32 FileControl_default_sendSeek(FileControl_default *self, FileRequest *request, s32 file, s32 offset, s32 origin)
{
    s32 interrupts = DIntr();
    FileCommandNumbers *command = (FileCommandNumbers *)FileControl_default_reserve(self, sizeof(FileCommandNumbers));
    if (!command) {
        if (interrupts)
            EIntr();
        return 0;
    }
    FileRequest_begin(request);
    request->flags.command = FILE_COMMAND_SEEK;
    command->size = sizeof(FileCommandNumbers);
    command->kind = FILE_COMMAND_SEEK;
    command->request = (s32)request;
    command->number = request->number;
    command->values[0] = file;
    command->values[1] = offset;
    command->values[2] = origin;
    SyncDCache(command, (u8 *)command + sizeof(FileCommandNumbers) - 1);
    if (interrupts)
        EIntr();
    return 1;
}

/* For reading and writing. inIop: address is one of the second processor. */
static inline s32 __attribute__((always_inline)) sendTransfer(FileControl_default *self, FileRequest *request, s32 file,
                                                              const void *address, s32 bytes, u8 inIop, s32 kind)
{
    s32 interrupts = DIntr();
    FileCommandTransfer *command = (FileCommandTransfer *)FileControl_default_reserve(self, sizeof(FileCommandTransfer));
    if (!command) {
        if (interrupts)
            EIntr();
        return 0;
    }
    FileRequest_begin(request);
    request->flags.command = kind;
    command->size = sizeof(FileCommandTransfer);
    command->kind = kind;
    command->request = (s32)request;
    command->number = request->number;
    command->file = file;
    command->address = (void *)address;
    command->bytes = bytes;
    command->inIop = inIop != 0;
    SyncDCache(command, (u8 *)command + sizeof(FileCommandTransfer) - 1);
    if (interrupts)
        EIntr();
    return 1;
}

s32 FileControl_default_sendRead(FileControl_default *self, FileRequest *request, s32 file, void *target, s32 bytes, u8 toIop)
{
    return sendTransfer(self, request, file, target, bytes, toIop, FILE_COMMAND_READ);
}

/* Not used: FileControl_default_write writes at once with sceWrite. */
s32 FileControl_default_sendWrite(FileControl_default *self, FileRequest *request, s32 file, const void *data, s32 bytes,
                                  u8 fromIop)
{
    return sendTransfer(self, request, file, data, bytes, fromIop, FILE_COMMAND_WRITE);
}

#ifdef VERSION_SCPS_15096
s32 FileControl_default_sendReadFile(FileControl_default *self, FileRequest *request, const char *path, void *target,
                                     s32 offset, s32 size, s32 flags)
{
    u32 length = (strlen(path) + 0x30) & ~0xF;
    s32 interrupts = DIntr();
    FileCommandReadFile *command = (FileCommandReadFile *)FileControl_default_reserve(self, length);
    if (command == 0) {
        if (interrupts)
            EIntr();
        return 0;
    }
    FileRequest_begin(request);
    request->flags.command = FILE_COMMAND_READ_FILE;
    command->size = length;
    command->kind = FILE_COMMAND_READ_FILE;
    command->request = (s32)request;
    if (self->allOnDisc)
        flags |= COMMAND_ON_DISC;
    command->number = request->number;
    command->target = target;
    command->offset = offset;
    command->bytes = size;
    command->flags = flags;
    strcpy(command->path, path);
    SyncDCache(command, (u8 *)command + length - 1);
    if (interrupts)
        EIntr();
    return 1;
}
#else
s32 FileControl_default_sendReadFile(FileControl_default *self, FileRequest *request, const char *path, void *target,
                                     s32 offset, s32 size, s32 flags, u8 toIop)
{
    u32 length = (strlen(path) + 0x30) & ~0xF;
    s32 interrupts = DIntr();
    FileCommandReadFile *command = (FileCommandReadFile *)FileControl_default_reserve(self, length);
    if (command == 0) {
        if (interrupts)
            EIntr();
        return 0;
    }
    FileRequest_begin(request);
    /* matching device: as in FileControl_default_sendOpen. */
    register u32 sentFlags asm("t4") = flags | COMMAND_ON_DISC;
    s16 *field = &command->flags;
    request->flags.command = FILE_COMMAND_READ_FILE;
    command->size = length;
    *(volatile s32 *)&command->kind = FILE_COMMAND_READ_FILE;
    command->request = (s32)request;
    *(void *volatile *)&command->target = target;
    register u32 allOnDisc asm("t6") = self->allOnDisc;
    s32 number = request->number;
    command->number = number;
    command->offset = offset;
    command->bytes = size;
    if (!allOnDisc) {
        sentFlags = flags;
        asm("" : "+r"(sentFlags));
    }
    asm("" : "+r"(field) : "r"(sentFlags));
    *field = sentFlags;
    command->toIop = toIop != 0;
    strcpy(command->path, path);
    SyncDCache(command, (u8 *)command + length - 1);
    if (interrupts)
        EIntr();
    return 1;
}
#endif

s32 FileControl_default_sendSetPaused(FileControl_default *self, FileRequest *request, s32 file, s32 paused)
{
    s32 interrupts = DIntr();
    FileCommandNumbers *command = (FileCommandNumbers *)FileControl_default_reserve(self, sizeof(FileCommandNumbers));
    if (!command) {
        if (interrupts)
            EIntr();
        return 0;
    }
    FileRequest_begin(request);
    request->flags.command = FILE_COMMAND_SET_PAUSED;
    command->size = sizeof(FileCommandNumbers);
    command->kind = FILE_COMMAND_SET_PAUSED;
    command->request = (s32)request;
    command->number = request->number;
    command->values[0] = file;
    command->values[1] = paused;
    SyncDCache(command, (u8 *)command + sizeof(FileCommandNumbers) - 1);
    if (interrupts)
        EIntr();
    return 1;
}

/* Sends what waits in the ring. True when the request is done; block: goes on until then. */
bool FileControl_default_waitRequest(FileControl_default *self, FileRequest *request, u8 block)
{
    if (block) {
        while (request->state >= 0)
            FileControl_default_sendCommands(self);
        return true;
    } else {
        FileControl_default_sendCommands(self);
        if (request->state < 0)
            return true;
        return false;
    }
}

/* False as long as the request is not done; the next one is the same. */
s32 FileControl_default_getRequestResult(FileControl_default *, FileRequest *request, s32 *result)
{
    if (request->state < 0) {
        *result = request->result;
        return 1;
    }
    return 0;
}

s32 FileControl_default_getRequestProgress(FileControl_default *, FileRequest *request, s32 *bytes)
{
    s32 state = request->state;
    if (state < 0) {
        *bytes = state & 0x1FFFFFF;
        return 1;
    }
    return 0;
}

/* The virtual functions of a FileControl. A request is the index in requests. */
s32 FileControl_default_update(FileControl_default *self)
{
    FileControl_default_sendCommands(self);
    return 1;
}

bool FileControl_default_wait(FileControl_default *self, s32 request, u8 block)
{
    return FileControl_default_waitRequest(self, &self->requests[request], block);
}

s32 FileControl_default_getInfo(FileControl_default *self, s32 *request, const char *path, FileInfo *info, u8 onDisc)
{
    s32 index = FileControl_default_takeRequest(self);
    s32 started = 0;
    *request = index;
    if (index >= 0)
        started = FileControl_default_sendGetInfo(self, &self->requests[index], path, info, onDisc ? COMMAND_ON_DISC : 0);
    return started;
}

s32 FileControl_default_readFolder(FileControl_default *self, s32 *request, const char *path, void *entries, s32 maxEntries,
                                   s32 maxNameBytes, u8 onDisc)
{
    s32 index = FileControl_default_takeRequest(self);
    s32 started = 0;
    *request = index;
    if (index >= 0)
        started = FileControl_default_sendReadFolder(self, &self->requests[index], path, entries, maxEntries, maxNameBytes,
                                                     onDisc ? COMMAND_ON_DISC : 0);
    return started;
}

#ifdef VERSION_SCPS_15096
s32 FileControl_default_readFile(FileControl_default *self, s32 *request, const char *path, void *target, s32 offset, s32 size,
                                 u8 onDisc)
{
    s32 index = FileControl_default_takeRequest(self);
    s32 started = 0;
    *request = index;
    if (index >= 0)
        started = FileControl_default_sendReadFile(self, &self->requests[index], path, target, offset, size,
                                                   onDisc ? COMMAND_ON_DISC : 0);
    return started;
}
#else
s32 FileControl_default_readFile(FileControl_default *self, s32 *request, const char *path, void *target, s32 offset, s32 size,
                                 u8 toIop, u8 onDisc)
{
    s32 index = FileControl_default_takeRequest(self);
    s32 started = 0;
    *request = index;
    if (index >= 0)
        started = FileControl_default_sendReadFile(self, &self->requests[index], path, target, offset, size,
                                                   onDisc ? COMMAND_ON_DISC : 0, toIop);
    return started;
}
#endif

/* Opens, writes and closes at once. *request does not become a request but the result: the bytes, below 0 an error. Nothing in
 * the game writes in this way. */
s32 FileControl_default_writeFile(FileControl_default *, s32 *request, const char *path, const void *data, s32 offset, s32 size)
{
    s32 file = sceOpen(path, FILE_READ | FILE_WRITE);
    if (file < 0) {
        *request = file;
    } else {
        if (offset != 0)
            sceLseek(file, offset, 0);
        *request = sceWrite(file, data, size);
        sceClose(file);
    }
    return 1;
}

/* As the one before: *request becomes the result, the number of the file (closed again) or an error. */
s32 FileControl_default_createFile(FileControl_default *, s32 *request, const char *path)
{
    s32 file = sceOpen(path, FILE_WRITE | FILE_CREATE | FILE_TRUNCATE, 0777);
    *request = file;
    if (file >= 0)
        sceClose(file);
    return 1;
}

/* A file for reading is opened by the second processor. One for writing is opened here at once and gets the mark of the
 * writer. */
#ifdef VERSION_SCPS_15096
s32 FileControl_default_open(FileControl_default *self, s32 *request, const char *path, s32 flags, s32 rights, s32,
                             u8 onDisc)
#else
s32 FileControl_default_open(FileControl_default *self, s32 *request, const char *path, s32 flags, s32 rights, s32 partStart,
                             s32 partEnd, s32, u8 onDisc)
#endif
{
    s32 index = FileControl_default_takeRequest(self);
    s32 started = 0;
    *request = index;
    if (index >= 0) {
        if (flags & FILE_WRITE) {
            FileRequest_begin(&self->requests[index]);
            self->requests[*request].flags.setCommand(FILE_COMMAND_OPEN);
            s32 file = sceOpen(path, flags, rights);
            started = 1;
            if (file >= 0)
                file |= FILE_OF_WRITER;
            self->resultOf(*request) = file;
            self->requests[*request].flags.setDone(true);
        } else {
#ifdef VERSION_SCPS_15096
            started = FileControl_default_sendOpen(self, &self->requests[index], path, flags, rights,
                                                   onDisc ? COMMAND_ON_DISC : 0);
#else
            started = FileControl_default_sendOpen(self, &self->requests[index], path, flags, rights, partStart, partEnd,
                                                   onDisc ? COMMAND_ON_DISC : 0);
#endif
        }
    }
    return started;
}

/* The mark of the writer says that the file was opened here. */
s32 FileControl_default_close(FileControl_default *self, s32 *request, s32 file)
{
    s32 index = FileControl_default_takeRequest(self);
    u8 openedHere = (file >> 29) & 1;
    s32 started = 0;
    *request = index;
    if (index >= 0) {
        if (openedHere) {
            FileRequest_begin(&self->requests[index]);
            self->requests[*request].flags.setCommand(FILE_COMMAND_CLOSE);
            index = sceClose(file & FILE_NUMBER_MASK);
            self->resultOf(*request) = index;
            self->requests[*request].flags.setDone(true);
            started = 1;
        } else {
            started = FileControl_default_sendClose(self, &self->requests[index], file & FILE_NUMBER_MASK);
        }
    }
    return started;
}

s32 FileControl_default_seek(FileControl_default *self, s32 *request, s32 file, s32 offset, s32 origin)
{
    s32 index = FileControl_default_takeRequest(self);
    s32 started = 0;
    *request = index;
    if (index >= 0)
        started = FileControl_default_sendSeek(self, &self->requests[index], file, offset, origin);
    return started;
}

s32 FileControl_default_read(FileControl_default *self, s32 *request, s32 file, void *target, s32 size, u8 toIop)
{
    s32 index = FileControl_default_takeRequest(self);
    s32 started = 0;
    *request = index;
    if (index >= 0)
        started = FileControl_default_sendRead(self, &self->requests[index], file, target, size, toIop);
    return started;
}

/* Writes at once: files for writing are always opened here. */
s32 FileControl_default_write(FileControl_default *self, s32 *request, s32 file, const void *data, s32 size)
{
    s32 index = FileControl_default_takeRequest(self);
    s32 started = 0;
    *request = index;
    if (index >= 0) {
        FileRequest_begin(&self->requests[index]);
        self->requests[*request].flags.setCommand(FILE_COMMAND_WRITE);
        index = sceWrite(file & FILE_NUMBER_MASK, data, size);
        self->resultOf(*request) = index;
        self->requests[*request].flags.setDone(true);
        started = 1;
    }
    return started;
}

s32 FileControl_default_setPaused(FileControl_default *self, s32 *request, s32 file, s32 paused)
{
    s32 index = FileControl_default_takeRequest(self);
    s32 started = 0;
    *request = index;
    if (index >= 0)
        started = FileControl_default_sendSetPaused(self, &self->requests[index], file, paused);
    return started;
}

/* Asks the second processor to end a request early; returns 0 if the number is not valid or the command does not fit
 * into the ring. */
s32 FileControl_default_cancel(FileControl_default *self, u32 request)
{
    s32 started;
    if (request < FILE_REQUESTS)
        started = FileControl_default_sendCancel(self, &self->requests[request]);
    else
        started = 0;
    return started;
}

s32 FileControl_default_getProgress(FileControl_default *self, u32 request, s32 *bytes)
{
    s32 done;
    if (request < FILE_REQUESTS)
        done = FileControl_default_getRequestProgress(self, &self->requests[request], bytes);
    else
        done = 0;
    return done;
}

s32 FileControl_default_getResult(FileControl_default *self, u32 request, s32 *result)
{
    s32 done;
    if (request < FILE_REQUESTS)
        done = FileControl_default_getRequestResult(self, &self->requests[request], result);
    else
        done = 0;
    return done;
}

b8 FileControl_default_release(FileControl_default *self, u32 request)
{
    return FileControl_default_freeRequest(self, request);
}

/*
 * An answer of the second processor, in an interrupt. An answer to a request that is free again, or used for something else,
 * only moves the end of the free part of the ring. A read is answered in parts, whose bytes are added up; its result is the
 * sum, or the error of the last part.
 */
void FileControl_default_onAnswer(FileAnswer *answer, FileControl_default *self)
{
    FileAnswerHead *head = &answer->head;
    FileRequest *request = answer->head.request;

    if (request->magic == FileRequest::MAGIC && request->number == answer->head.number) {
        if (answer->head.kind == FILE_COMMAND_GET_INFO)
            memcpy(answer->target, answer->data, sizeof(FileInfo));
        if (answer->head.kind == FILE_COMMAND_READ && answer->head.value >= 0)
            request->progress += answer->head.value;
        if (head->last != 0) {
            s32 result = head->value;
            if (head->kind == FILE_COMMAND_READ && result >= 0)
                result = request->state & 0x1FFFFFF;
            request->result = result;     /* in memory before the flag */
            request->flags.setDone(true);
        }
    }
    self->done = self->begin + (head->ringPlace - self->iopRing);
    __asm__ volatile("sync.l; ei");     /* ExitHandler() of the SDK */
}

/*
 * Sends the new commands to the ring of the second processor, unless the last transfer still runs. Only the part up to the end
 * of the ring: the next call sends the rest. Called again and again by update and wait. The packet of the SIF command is empty,
 * only its transfer counts. Returns 1 if a transfer was started.
 */
s32 FileControl_default_sendCommands(FileControl_default *self)
{
    if (self->transfer) {
        if (sceSifDmaStat(self->transfer) >= 0)
            return 0;
        self->sent = self->sending;
    }
    if (self->write == self->sent)
        return 0;

    s32 interrupts = DIntr();
    u8 *source = self->sent;
    s32 size = (source < self->write ? self->write : self->end) - source;
    s32 target = self->iopRing + (source - self->begin);
    if (interrupts)
        EIntr();

    self->transfer = sceSifSendCmd(self->sifCommand, fileControl_sifPacket, 16, source, target, size);
    if (!self->transfer)
        return 0;

    interrupts = DIntr();
    self->sending = self->sent + size;
    if (self->sending >= self->end)
        self->sending = self->begin;
    if (interrupts)
        EIntr();
    return 1;
}

/* Marks a request as used and gives it a number, if it has none. */
void FileRequest_begin(FileRequest *self)
{
    if (self->magic != FileRequest::MAGIC) {
        self->magic = FileRequest::MAGIC;
        if (++FileRequest_lastNumber == 0)
            FileRequest_lastNumber = 1;
        self->number = FileRequest_lastNumber;
    }
}

}
