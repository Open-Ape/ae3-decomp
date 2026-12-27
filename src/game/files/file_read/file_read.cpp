/*
 * The reader of files: whole files, preloaded files, chunk files and the open file (include/game/files/file_read.h says what
 * each of them is for). Everything goes through the file system object of the game (file_system.h), which works in the
 * background: a request gets a number, and one asks for the result later.
 *
 * The classes from below to above:
 *   FileReadTask      reads one file or a part of it
 *   FilePreload       a list of tasks and the memory for them
 *   ChunkFile         the places for the chunks of one file and the task that fills them
 *   OpenFile          a file that stays open, for streamed sound
 *   FileReaderImpl    all of them, and the loaded files: a map from directories to maps from names to FileData
 *   FileReader        what the rest of the game sees
 */
/* matching device: the lists and strings take their memory from malloc, as in the library of the game. */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <map>
#include <queue>
#include <string>
#include <vector>
#include "game/files/file_read.h"
#include "game/system/memory_manager.h"
#include "game/system/region.h"
#include "file_system.h"

/* matching device: the executable has these functions from other sources. */
extern template void std::vector<int>::_M_insert_aux(std::vector<int>::iterator, const int &);
extern template std::string &std::string::_M_replace_safe(iterator, iterator, const char *, const char *);
extern template std::string &std::string::_M_replace_safe(iterator, iterator, iterator, iterator);
extern template char *std::string::_S_construct(const char *, const char *, const std::allocator<char> &,
                                                std::forward_iterator_tag);

using std::string;
using std::vector;

extern "C" {
u32 strlen(const char *);
int strcmp(const char *, const char *);
void *memcpy(void *, const void *, u32);
int sprintf(char *, const char *, ...);
void FlushCache(int);

extern char fileRootPath[];                 /* "debug/jp/": the directory on the disc in which all files are */
extern const char *fileSharedDirectories[]; /* ends with 0 */

/* The file system (game/files/file_system.h). Each request stores its number and returns whether it was accepted.
 * matching device: declared here because the results have to be u8; with bool, as in the header, three functions of the
 * Japanese version come out differently. */
u8 FileSystem_getInfo(FileSystem *files, s32 *request, const char *path, struct FileStatus *status);     /* size and kind */
u8 FileSystem_readFolder(FileSystem *files, s32 *request, const char *path, void *buffer, s32 entrySize, s32 maxEntries);
#ifdef VERSION_SCPS_15096
u8 FileSystem_readFile(FileSystem *files, s32 *request, const char *path, void *buffer, s32 offset, s32 size);
u8 FileSystem_openOnDisc(FileSystem *files, s32 *request, const char *path, s32 flags, s32 rights);
#else
u8 FileSystem_readFile(FileSystem *files, s32 *request, const char *path, void *buffer, s32 offset, s32 size, u8 toIop);
u8 FileSystem_openOnDisc(FileSystem *files, s32 *request, const char *path, s32 flags, s32 rights, s32 partStart,
                 s32 partEnd);
#endif
u8 FileSystem_close(FileSystem *files, s32 *request, s32 handle);
u8 FileSystem_seek(FileSystem *files, s32 *request, s32 handle, s32 offset, s32 whence);
u8 FileSystem_read(FileSystem *files, s32 *request, s32 handle, void *buffer, s32 size, u8 toIop);
u8 FileSystem_wait(FileSystem *files, s32 request, u8 wait, s32 unused);                              /* is it done? */
u8 FileSystem_getResult(FileSystem *files, s32 request, s32 *result);
u8 FileSystem_release(FileSystem *files, s32 request);                                            /* forget the request */

s32 gzinf_getUnpackedSize(void *packed);                            /* the size of packed data when unpacked */
void gzinf_unpackInPlace(void *packed, u32 size, s32 unpackedSize);  /* unpacks data in its place */
}

/* What the file system knows about a file: FileInfo of game/files/file_system.h. */
struct FileStatus {
    u32 mode;                               /* 0x2000: an ordinary file */
    u32 attributes;
    s32 size;
    u8 times[0x18];
    u32 sizeHigh;
    u32 unknown_28[6];
};

enum { FILE_STATUS_IS_FILE = 0x2000 };

/* For opening a file: the flag of the system for reading only, and the rights that it wants to have too. */
enum { OPEN_READ_ONLY = 1, OPEN_RIGHTS = 0666 };

enum FileReadTaskState {
    TASK_NEW = 0,
    TASK_ASKS_SIZE = 1,
    TASK_KNOWS_SIZE = 2,                    /* waits for a buffer */
    TASK_READS = 3,
    TASK_DONE = 4,
    TASK_FAILED = 5
};

/* A file that somebody asked for. */
struct FileData {
    void *data;                             /* 0x00: 0 as long as the file is not there */
    s32 size;                               /* 0x04: in bytes, unpacked */
    FileReadAllocator *allocator;           /* 0x08 */
    s32 state;                              /* 0x0C: FileDataState */

    FileData(FileReadAllocator *allocator) : data(0), size(0), allocator(allocator), state(FILE_DATA_NEW) {}
    /* Frees the bytes of the file. */
    void release()
    {
        if (data)
            allocator->release(data);
    }
};

/* Reads one file or a part of it: first asks for its size, then waits until somebody gives it a buffer. */
struct FileReadTask {
    string path;                            /* 0x00 */
    void *buffer;                           /* 0x04 */
    s32 size;                               /* 0x08 */
    s32 offset;                             /* 0x0C */
    s32 length;                             /* 0x10 */
    s32 request;                            /* 0x14 */
    FileReadTaskState state;                /* 0x18 */
    FileStatus status;                      /* 0x1C */
    s32 result;                             /* 0x5C: bytes read, or an error below zero */
    FileData *target;                       /* 0x60: the file this is for, or 0 */

    FileReadTask(const string &path) : path(path), buffer(0), size(-1), request(0), state(TASK_NEW), target(0) {}
};

/* Files that are read before they are needed, in a piece of the heap that is free at the time. */
struct FilePreload {
    u8 *buffer;                             /* 0x00 */
    s32 size;                               /* 0x04 */
    s32 used;                               /* 0x08 */
    vector<FileReadTask *> tasks;           /* 0x0C */

    FilePreload(void *buffer, s32 size) : buffer((u8 *)buffer), size(size), used(0) {}
    ~FilePreload();
};

/* The states of a place for a chunk. */
enum ChunkState {
    CHUNK_FREE = 0,
    CHUNK_WAITS = 1,                        /* has a place, but is not being read yet */
    CHUNK_IS_READ = 2,
    CHUNK_LOADED = 3,
    CHUNK_UNUSED = 4                        /* nobody uses it any more; its place is free in the next step */
};

struct ChunkSlot {
    s32 chunk;                              /* 0x00: its number in the file, or -1 */
    s32 users;                              /* 0x04 */
    ChunkState state;                       /* 0x08 */
};

enum ChunkFileState {
    CHUNK_FILE_READS_HEAD = 0,
    CHUNK_FILE_READS_CHUNK = 1,
    CHUNK_FILE_RELEASES = 2,                /* a place becomes free */
    CHUNK_FILE_IDLE = 3
};

/* A file of pieces of the same size, of which some are in memory. */
struct ChunkFile {
    string path;                            /* 0x00 */
    FileReadAllocator *allocator;           /* 0x04 */
    s32 headSize;                           /* 0x08 */
    s32 chunkSize;                          /* 0x0C: in memory */
    s32 count;                              /* 0x10: places for chunks */
    s32 packedSize;                         /* 0x14: size of a chunk in the file, or 0 if they are not packed */
    vector<int> waiting;                    /* 0x18: numbers of chunks for which there was no place */
    s32 state;                              /* 0x24: ChunkFileState */
    void *head;                             /* 0x28 */
    u8 *chunks;                             /* 0x2C */
    FileReadTask *task;                     /* 0x30 */
    ChunkSlot *slots;                       /* 0x34 */
    s32 current;                            /* 0x38: the place that is being read */

    ChunkFile(const char *path, FileReadAllocator *allocator, s32 headSize, s32 chunkSize, s32 count, s32 packedSize);
    ~ChunkFile();
};

/* An open file, read by position. */
struct OpenFile {
    s32 handle;                             /* 0x00 */
    s32 request;                            /* 0x04: -1 if nothing is going on */
    s32 result;                             /* 0x08 */

    ~OpenFile() {}
};

struct FileMap : std::map<string, FileData *> {};       /* the files of one directory by name */
typedef std::map<string, FileMap *> DirectoryMap;       /* by path, without a slash at the start or end */

enum { MAX_CHUNK_FILES = 4, MAX_OPEN_FILES = 1 };

/* What stands behind the FileReader. */
struct FileReaderImpl {
    string directory;                       /* 0x00: the current directory */
    DirectoryMap directories;               /* 0x04 */
    FilePreload *preload;                   /* 0x10 */
    std::queue<FileReadTask *> tasks;       /* 0x14: whole files, read one after the other */
    ChunkFile *chunkFiles[MAX_CHUNK_FILES]; /* 0x3C */
    OpenFile *openFiles[MAX_OPEN_FILES];    /* 0x4C */

    FileReaderImpl() : preload(0)
    {
        for (int i = 0; i < MAX_CHUNK_FILES; ++i)
            chunkFiles[i] = 0;
        openFiles[0] = 0;
    }
};

/* One file in a FileList. */
struct FileListEntry {
    string name;                            /* 0x00 */
    string extension;                       /* 0x04 */
    void *data;                             /* 0x08 */
    s32 size;                               /* 0x0C */

    FileListEntry(const string &path, void *data, s32 size);
};

/* What stands behind a FileList. */
struct FileListState {
    vector<FileListEntry> entries;          /* 0x00 */
    u32 present;                            /* 0x0C: the number of the present entry */

    FileListState() : present(0) {}
    void *findData(const char *name);
    /* As findData. */
    s32 findSize(const char *name)
    {
        string key(name);
        for (FileListEntry *entry = &*entries.begin();; ++entry) {
            if (entry == &*entries.end())
                return 0;
            if (entry->name == key)
                return entry->size;
        }
    }
};

/* The entries of a directory on the disc. The class name is original. */
class DirInfo {
public:
    /* The buffer has 5120 bytes for the entries and the names. The table with the addresses of the names lies between them and
     * takes a part of the room for the names. */
    enum { BUFFER_SIZE = 0x1400, MAX_ENTRIES = 64, MAX_NAME_BYTES = 1024 };

    DirInfo();
    ~DirInfo();

    FileStatus *buffer;                     /* 0x00 */
    char **names;                           /* 0x04 */
    FileStatus *entries;                    /* 0x08 */
    s32 request;                            /* 0x0C */
    s32 result;                             /* 0x10: number of entries, or an error below zero */
    s32 count;                              /* 0x14 */
};

extern "C" {
void FileRead_selectSharedLanguage(string &path);
s32 FileReadTask_update(FileReadTask *self, u8 wait);
s32 FileReadTask_read(FileReadTask *self, void *buffer, s32 offset, s32 length);
}

/* Three allocators: the base class, the one for a buffer of its owner and the one for the ordinary heap. Sizes are in bytes. */
FileReadAllocator::~FileReadAllocator()
{
}

/* The size of a block is rounded up to a multiple of 16 bytes. Nothing checks whether the buffer is large enough: the reader
 * asks getFree before, but if the room is too small it only gives up the preloaded files and goes on. */
void *FileReadBufferAllocator::doalloc(int size, const char *)
{
    u8 *block = next;
    last = block;
    next = block + (size + 15) / 16 * 16;
    return block;
}

/* A single file cannot be freed. */
void FileReadBufferAllocator::dofree(void *)
{
}

/* Works only for the block that was handed out last: it grows or shrinks in its place. */
void *FileReadBufferAllocator::dorealloc(void *block, int size)
{
    next = (u8 *)block + (size + 15) / 16 * 16;
    return block;
}

/* Gives up all files in the buffer. The owner calls it before it loads the next file into the same buffer. */
extern "C" void FileReadBufferAllocator_clear(FileReadBufferAllocator *self)
{
    self->last = 0;
    self->next = self->begin;
}

/* The same as the virtual function below, for callers that know the class. Nobody calls it. */
extern "C" s32 FileReadBufferAllocator_getFree(FileReadBufferAllocator *self)
{
    return self->begin + self->size - self->next;
}

int FileReadBufferAllocator::getFree()
{
    return begin + size - next;
}

void *FileReadDefaultAllocator::doalloc(int size, const char *name)
{
    return MemoryManager_allocate(size, name ? name : "FileReadDefaultAllocator", __PRETTY_FUNCTION__);
}

void FileReadDefaultAllocator::dofree(void *block)
{
    MemoryManager_free(block);
}

/* Makes a block larger or smaller in its place, or returns 0 if the free memory behind it is not enough. */
void *FileReadDefaultAllocator::dorealloc(void *block, int size)
{
    if (MemoryManager_getLargestFreeAfter(block) >= size)
        return MemoryManager_reallocate(block, size);
    return 0;
}

int FileReadDefaultAllocator::getFree()
{
    return MemoryManager_getLargestFree();
}

/* The data of the file with this name (without extension), or 0. */
void *FileListState::findData(const char *name)
{
    string key(name);
    for (FileListEntry *entry = &*entries.begin();; ++entry) {
        if (entry == &*entries.end())
            return 0;
        if (entry->name == key)
            return entry->data;
    }
}

/* Divides the name of a file at the first point; a file without a point has an empty extension. */
FileListEntry::FileListEntry(const string &path, void *data, s32 size) : data(data), size(size)
{
    string::size_type point = path.find('.');
    if (point == string::npos) {
        name = path;
        extension = "";
    } else {
        name = path.substr(0, point);
        extension = path.substr(point + 1);
    }
}

/* A list is made on the stack for one loop over the files of a directory and ends with it. */
FileList::FileList() : state(new FileListState)
{
}

FileList::~FileList()
{
    delete state;
}

extern "C" {
/* Empties the list, before it is filled again. */
void FileList_clear(FileList *self)
{
    FileListState *state = self->state;
    state->entries.clear();
    state->present = 0;
}

void FileList_rewind(FileList *self)
{
    self->state->present = 0;
}

s32 FileList_atEnd(FileList *self)
{
    return self->state->present >= self->state->entries.size();
}

s32 FileList_getSize(FileList *self)
{
    return self->state->entries[self->state->present].size;
}

const char *FileList_getName(FileList *self)
{
    return self->state->entries[self->state->present].name.c_str();
}

const char *FileList_getExtension(FileList *self)
{
    return self->state->entries[self->state->present].extension.c_str();
}

void FileList_next(FileList *self)
{
    ++self->state->present;
}

void *FileList_getData(FileList *self)
{
    return self->state->entries[self->state->present].data;
}

void *FileList_findData(FileList *self, const char *name)
{
    return self->state->findData(name);
}

s32 FileList_findSize(FileList *self, const char *name)
{
    return self->state->findSize(name);
}

}

/* The buffer comes from the ordinary heap and lives as long as the object. */
DirInfo::DirInfo() : request(0), result(0)
{
    buffer = (FileStatus *)MemoryManager_allocate(BUFFER_SIZE, "directory info.", __PRETTY_FUNCTION__);
}

DirInfo::~DirInfo()
{
    MemoryManager_free(buffer);
}

extern "C" {
/* Reads the entries of a directory and waits for them. Returns 0 if there is no such directory. */
s32 DirInfo_read(DirInfo *self, const string &path)
{
    FileSystem *files = fileSystem();
#ifdef VERSION_SCPS_15096
    if (!FileSystem_readFolder(files, &self->request, (string(fileRootPath) + path).c_str(), self->buffer, DirInfo::MAX_ENTRIES,
                       DirInfo::MAX_NAME_BYTES))
        return 0;
#else
    string full(fileRootPath);
    full += path;
    FileRead_selectSharedLanguage(full);
    if (!FileSystem_readFolder(files, &self->request, full.c_str(), self->buffer, DirInfo::MAX_ENTRIES,
                       DirInfo::MAX_NAME_BYTES))
        return 0;
#endif
    FileSystem_wait(files, self->request, 1, 0);
    FileSystem_getResult(files, self->request, &self->result);
    FileSystem_release(files, self->request);
    if (self->result < 0)
        return 0;
    self->count = self->result;
    self->entries = self->buffer;
    self->names = (char **)(self->buffer + self->result);
    return 1;
}

/* The part of a path behind the last slash. It is the tag under which the memory of a file is found in the heap. */
const char *FileRead_getNameWithoutDirectory(const string &path)
{
    const char *text = path.c_str();
    string::size_type slash = path.rfind('/');
    return slash == string::npos ? text : text + slash + 1;
}

/* One step of a task: sends the first request, or looks whether the present one is done. With wait != 0 it waits for it.
 * Returns 0 when there is nothing more to do for the moment: the task is done, has failed or needs a buffer. */
s32 FileReadTask_update(FileReadTask *self, u8 wait)
{
    FileSystem *files = fileSystem();
    if (self->state == TASK_DONE || self->state == TASK_FAILED)
        return 0;
    if (self->state == TASK_KNOWS_SIZE)
        return 0;
    if (self->state == TASK_NEW) {
#ifdef VERSION_SCPS_15096
        if (!FileSystem_getInfo(files, &self->request, (string(fileRootPath) + self->path).c_str(), &self->status)) {
#else
        string full(fileRootPath);
        full += self->path;
        FileRead_selectSharedLanguage(full);
        if (!FileSystem_getInfo(files, &self->request, full.c_str(), &self->status)) {
#endif
            self->state = TASK_FAILED;
            return 0;
        }
        self->state = TASK_ASKS_SIZE;
    }
    if (FileSystem_wait(files, self->request, wait, 0) == 1) {
        s32 result;
        FileSystem_getResult(files, self->request, &result);
        FileSystem_release(files, self->request);
        if (result < 0) {
            self->result = result;
            self->state = TASK_FAILED;
            return 0;
        }
        switch (self->state) {
        case TASK_ASKS_SIZE:
            self->state = TASK_KNOWS_SIZE;
            self->size = self->status.size;
            return 1;
        case TASK_READS:
            self->result = result;
            self->state = TASK_DONE;
            FlushCache(0);
            return 1;
        }
    }
    return 1;
}

/* Begins to read `length` bytes (0 or less: the whole file) from this offset. Returns 0 if the request was refused. */
s32 FileReadTask_read(FileReadTask *self, void *buffer, s32 offset, s32 length)
{
    FileSystem *files = fileSystem();
    self->buffer = buffer;
    self->offset = offset;
    if (length > 0)
        self->length = length;
    else
        self->length = self->size;
    FlushCache(0);
#ifdef VERSION_SCPS_15096
    if (!FileSystem_readFile(files, &self->request, (string(fileRootPath) + self->path).c_str(), self->buffer, self->offset,
                       self->length)) {
#else
    string full(fileRootPath);
    full += self->path;
    FileRead_selectSharedLanguage(full);
    if (!FileSystem_readFile(files, &self->request, full.c_str(), self->buffer, self->offset, self->length, 0)) {
#endif
        self->state = TASK_FAILED;
        return 0;
    }
    self->state = TASK_READS;
    return 1;
}

static inline s32 isFinished(FileReadTask *self)
{
    s32 state = self->state;
    s32 finished = 0;
    if (state == TASK_DONE || state == TASK_FAILED || state == TASK_KNOWS_SIZE)
        finished = 1;
    return finished;
}

/* With wait != 0 all steps up to the next stop. Otherwise one step; the result says whether the task has stopped. */
s32 FileReadTask_run(FileReadTask *self, u8 wait)
{
    if (wait) {
        while (FileReadTask_update(self, wait) == 1) {
        }
        return 1;
    }
    FileReadTask_update(self, 0);
    return isFinished(self);
}

/* The number of the task that has read this file, or -1. *isPartial becomes 0 if the whole file is there, 1 if the memory
 * was only enough for its beginning, and -1 if it was not found. The path stands in the task with a slash in front. */
s32 FilePreload_find(FilePreload *self, const char *path, s32 *isPartial)
{
    string full("/");
    full += path;
    for (u32 i = 0; i < self->tasks.size(); ++i) {
        FileReadTask *task = self->tasks[i];
        if (task->state == TASK_DONE && task->path == full) {
            *isPartial = task->size != task->length;
            return i;
        }
    }
    *isPartial = -1;
    return -1;
}

/* Forgets all files that have not been begun yet. */
void FilePreload_removeNew(FilePreload *self)
{
    vector<FileReadTask *>::iterator it = self->tasks.begin();
    while (it != self->tasks.end()) {
        if ((*it)->state == TASK_NEW) {
            delete *it;
            self->tasks.erase(it);
        } else {
            ++it;
        }
    }
}

/* Copies a preloaded file, at most `size` bytes, and returns how many it was. */
s32 FilePreload_copy(FilePreload *self, s32 index, void *buffer, s32 size)
{
    FileReadTask *task = self->tasks[index];
    if (task->length < size)
        size = task->length;
    memcpy(buffer, task->buffer, size);
    return size;
}

/* Nobody calls it. */
FileReadTask *FilePreload_getTask(FilePreload *self, s32 index)
{
    return self->tasks[index];
}

}

struct DeleteTask {
    void operator()(FileReadTask *task) const { delete task; }
};

/* The buffer is freed by the owner before. */
FilePreload::~FilePreload()
{
    std::for_each(tasks.begin(), tasks.end(), DeleteTask());
}

extern "C" {
/* Appends a file to the list. Returns false if it is there already. */
bool FilePreload_add(FilePreload *self, const char *path)
{
    string key(path);
    for (u32 i = 0; i < self->tasks.size(); ++i) {
        if (self->tasks[i]->path == key)
            return false;
    }
    self->tasks.push_back(new FileReadTask(key));
    return true;
}

/* One step of the files, one after the other: the first one that is still being read ends the loop (result 1). A file that
 * does not fit is read as far as it goes in steps of one sector (2048 bytes); when less than that is left, it fails. Smaller
 * files behind it can still fit. */
s32 FilePreload_update(FilePreload *self, u8 wait)
{
    for (u32 i = 0; i < self->tasks.size(); ++i) {
        FileReadTask *task = self->tasks[i];
        if (task->state == TASK_KNOWS_SIZE) {
            s32 size = task->size;
            s32 room = self->size - self->used;
            if (size < room) {
                FileReadTask_read(task, self->buffer + self->used, 0, size);
                self->used += (self->tasks[i]->size + 15) & ~15;
            } else {
                s32 length = room / 2048 * 2048;
                if (length >= 2048) {
                    FileReadTask_read(task, self->buffer + self->used, 0, length);
                    self->used += length;
                } else {
                    task->state = TASK_FAILED;
                }
            }
        }
        if (FileReadTask_update(self->tasks[i], wait))
            return 1;
    }
    return 0;
}

/* Whether all files are read or have failed. */
bool FilePreload_isDone(FilePreload *self)
{
    for (u32 i = 0; i < self->tasks.size(); ++i) {
        s32 state = self->tasks[i]->state;
        if (state != TASK_DONE && state != TASK_FAILED)
            return false;
    }
    return true;
}

}

/* Takes the memory and begins to read the head, if there is one. */
ChunkFile::ChunkFile(const char *path, FileReadAllocator *allocator, s32 headSize, s32 chunkSize, s32 count, s32 packedSize)
    : path(path), allocator(allocator), headSize(headSize), chunkSize(chunkSize), count(count), packedSize(packedSize),
      head(0), chunks(0), task(0), slots(0)
{
    if (count > 0) {
        chunks = (u8 *)allocator->alloc(chunkSize * count, "ChunkFile");
        slots = (ChunkSlot *)allocator->alloc(this->count * sizeof(ChunkSlot), "ChunkFile");
        for (s32 i = 0; i < this->count; i++) {
            ChunkSlot *slot = slots + i;
            slot->chunk = -1;
            slot->state = CHUNK_FREE;
            slot->users = 0;
        }
    }
    if (this->headSize > 0) {
        head = allocator->alloc(this->headSize, "ChunkFile");
        task = new FileReadTask(this->path);
        FileReadTask_read(task, head, 0, this->headSize);
        state = CHUNK_FILE_READS_HEAD;
    } else {
        state = CHUNK_FILE_IDLE;
    }
}

extern "C" {
bool ChunkFile_update(ChunkFile *self, u8 wait);

/* Takes the memory for the chunks, for files whose head says how large they are. */
void ChunkFile_setChunkSize(ChunkFile *self, s32 chunkSize, s32 count, s32 packedSize)
{
    self->chunkSize = chunkSize;
    self->packedSize = packedSize;
    self->count = count;
    self->chunks = (u8 *)self->allocator->alloc(chunkSize * count, "ChunkFile");
    self->slots = (ChunkSlot *)self->allocator->alloc(self->count * sizeof(ChunkSlot), "ChunkFile");
    for (s32 i = 0; i < self->count; i++) {
        ChunkSlot *slot = self->slots + i;
        slot->chunk = -1;
        slot->users = 0;
        slot->state = CHUNK_FREE;
    }
}
}

/* Waits until nothing is being read any more, then frees the memory. */
ChunkFile::~ChunkFile()
{
    ChunkFile_update(this, 1);
    allocator->release(slots);
    allocator->release(head);
    allocator->release(chunks);
    delete task;
}

extern "C" {
/* The bytes from the start of the file, or 0 as long as they are being read. */
void *ChunkFile_getHead(ChunkFile *self)
{
    void *head = 0;
    if (self->state != CHUNK_FILE_READS_HEAD)
        head = self->head;
    return head;
}

/* Begins to read a chunk into a place. A packed chunk is read to the start of its place and unpacked there afterwards. */
void ChunkFile_readChunk(ChunkFile *self, s32 slot, s32 chunk)
{
    self->task = new FileReadTask(self->path);
    s32 offset;
    if (self->packedSize == 0)
        offset = self->headSize + self->chunkSize * chunk;
    else
        offset = self->headSize + self->packedSize * chunk;
    s32 length = self->packedSize;
    if (length == 0)
        length = self->chunkSize;
    FileReadTask_read(self->task, self->chunks + self->chunkSize * slot, offset, length);
    self->current = slot;
}

/* The place of a chunk, or -1. */
s32 ChunkFile_findSlot(ChunkFile *self, s32 chunk)
{
    for (s32 i = 0; i < self->count; i++) {
        if (self->slots[i].chunk == chunk)
            return i;
    }
    return -1;
}

/* A free place, or -1. */
s32 ChunkFile_findFreeSlot(ChunkFile *self)
{
    for (s32 i = 0; i < self->count; i++) {
        if (self->slots[i].state == CHUNK_FREE)
            return i;
    }
    return -1;
}

/* One more user for a chunk. If it is not in memory, it gets a place, or waits in the list until one is free. Returns the
 * place, or -1 if it has to wait. */
s32 ChunkFile_requestChunk(ChunkFile *self, s32 chunk)
{
    s32 slot = ChunkFile_findSlot(self, chunk);
    if (slot < 0) {
        slot = ChunkFile_findFreeSlot(self);
        if (slot >= 0) {
            ChunkSlot *free = self->slots + slot;
            free->chunk = chunk;
            free->users = 1;
            free->state = CHUNK_WAITS;
        } else {
            self->waiting.push_back(chunk);
        }
    } else {
        if (self->slots[slot].state == CHUNK_UNUSED)
            self->slots[slot].state = CHUNK_LOADED;
        self->slots[slot].users++;
    }
    return slot;
}

/* The bytes of a chunk, or 0 if it is not there (yet). */
void *ChunkFile_getChunk(ChunkFile *self, s32 chunk)
{
    s32 slot = ChunkFile_findSlot(self, chunk);
    if (slot >= 0 && self->slots[slot].state == CHUNK_LOADED)
        return self->chunks + self->chunkSize * slot;
    return 0;
}

/* The number of places that are in use. Nobody calls it. */
s32 ChunkFile_countUsedSlots(ChunkFile *self)
{
    s32 used = 0;
    for (s32 i = 0; i < self->count; i++) {
        ChunkSlot *slot = self->slots + i;
        if (slot->state != CHUNK_FREE)
            used++;
    }
    return used;
}

/* One user less. A chunk without users gives up its place in one of the next steps; one that still waits leaves the list.
 * Returns false if the chunk is unknown. */
bool ChunkFile_releaseChunk(ChunkFile *self, s32 chunk)
{
    s32 slot = ChunkFile_findSlot(self, chunk);
    if (slot < 0) {
        for (vector<int>::iterator it = self->waiting.begin(); it != self->waiting.end(); ++it) {
            if (*it == chunk) {
                self->waiting.erase(it);
                return true;
            }
        }
        return false;
    }
    self->slots[slot].users--;
    return true;
}

/* One step: finishes what has been read (a packed chunk is unpacked; the number at the start of its last 16 bytes is its size
 * without the filling), begins to read the next chunk that has a place, and gives places that became free to the chunks that
 * wait. With wait != 0 it goes on until nothing is left to read. The result says whether nothing is being read. */
bool ChunkFile_update(ChunkFile *self, u8 wait)
{
    for (;;) {
        if (self->task) {
            FileReadTask_update(self->task, wait);
            if (self->task->state == TASK_DONE) {
                switch (self->state) {
                case CHUNK_FILE_READS_HEAD:
                    self->state = CHUNK_FILE_IDLE;
                    break;
                case CHUNK_FILE_READS_CHUNK:
                    if (self->packedSize > 0) {
                        u8 *data = self->chunks + self->chunkSize * self->current;
                        gzinf_unpackInPlace(data, *(s32 *)(data + self->packedSize - 16), self->chunkSize);
                    }
                    self->state = CHUNK_FILE_IDLE;
                    self->slots[self->current].state = CHUNK_LOADED;
                    break;
                }
                delete self->task;
                self->task = 0;
            }
        }
        if (self->state == CHUNK_FILE_RELEASES || self->state == CHUNK_FILE_IDLE) {
            s32 found = 0;
            for (s32 i = 0; i < self->count; i++) {
                ChunkSlot *slot = &self->slots[i];
                s32 state = slot->state;
                if (state > 0) switch (state) {
                case CHUNK_IS_READ:
                    break;
                case CHUNK_WAITS:
                    ChunkFile_readChunk(self, i, slot->chunk);
                    slot->state = CHUNK_IS_READ;
                    self->state = state;
                    found = 1;
                    break;
                case CHUNK_LOADED:
                    if (slot->users == 0) {
                        slot->state = CHUNK_UNUSED;
                        self->state = CHUNK_FILE_RELEASES;
                        found = 1;
                    }
                    break;
                case CHUNK_UNUSED:
                    slot->state = CHUNK_FREE;
                    slot->chunk = -1;
                    self->state = CHUNK_FILE_IDLE;
                    slot->users = 0;
                    break;
                }
                if (found)
                    break;
            }
        }
        if (self->state == CHUNK_FILE_IDLE && !self->waiting.empty()) {
            s32 chunk = self->waiting.front();
            s32 slot = ChunkFile_findSlot(self, chunk);
            if (slot < 0) {
                slot = ChunkFile_findFreeSlot(self);
                if (slot >= 0) {
                    ChunkSlot *free = &self->slots[slot];
                    free->users = 1;
                    free->chunk = chunk;
                    free->state = CHUNK_WAITS;
                    self->waiting.erase(self->waiting.begin());
                }
            } else {
                /* A mistake of the original: the chunk is not taken from the list. This happens when a chunk was asked for
                 * twice while it had no place; then each step counts one more user, and the chunks behind it wait for ever. */
                if (self->slots[slot].state == CHUNK_UNUSED)
                    self->slots[slot].state = CHUNK_LOADED;
                self->slots[slot].users++;
            }
        }
        if (!wait || (self->state == CHUNK_FILE_IDLE && self->waiting.empty()))
            return self->state == CHUNK_FILE_IDLE;
    }
}

/* Begins to read at the present position. Only one request at a time is possible: false if there is one already. toIop: the
 * buffer lies in the memory of the second processor, where the sound driver runs. */
bool OpenFile_read(OpenFile *self, void *buffer, s32 size, u8 toIop)
{
    if (self->request >= 0)
        return 0;
    return FileSystem_read(fileSystem(), &self->request, self->handle, buffer, size, toIop) != 0;
}

/* Whether the last request is done; with wait != 0 it waits for it. */
bool OpenFile_update(OpenFile *self, u8 wait)
{
    if (self->request < 0)
        return 1;
    FileSystem *files = fileSystem();
    if (FileSystem_wait(files, self->request, wait, 0)) {
        FileSystem_getResult(files, self->request, &self->result);
        FileSystem_release(files, self->request);
        self->request = -1;
        return 1;
    }
    return 0;
}

/* Waits for the last request and closes the file. */
s32 OpenFile_close(OpenFile *self)
{
    OpenFile_update(self, 1);
    FileSystem *files = fileSystem();
    FileSystem_close(files, &self->request, self->handle);
    FileSystem_wait(files, self->request, 1, 0);
    FileSystem_getResult(files, self->request, &self->result);
    FileSystem_release(files, self->request);
    return 1;
}

/* Begins to move the position. Returns false if another request is not done yet. */
bool OpenFile_seek(OpenFile *self, s32 offset, s32 whence)
{
    if (OpenFile_update(self, 0))
        return FileSystem_seek(fileSystem(), &self->request, self->handle, offset, whence) != 0;
    return 0;
}

/* The size of a file, without the directory of the language in front of the path. Nobody calls it. */
bool FileReaderImpl_getFileSize(FileReaderImpl *, const char *path, s32 *size)
{
    FileStatus status;
    s32 request, result;
    FileSystem *files = fileSystem();
    if (!FileSystem_getInfo(files, &request, path, &status))
        return false;
    if (!FileSystem_wait(files, request, 1, 0)) {
        FileSystem_release(files, request);
        return false;
    }
    FileSystem_getResult(files, request, &result);
    if (result < 0) {
        FileSystem_release(files, request);
        return false;
    }
    FileSystem_release(files, request);
    *size = status.size;
    return true;
}

/* Reads a file into a buffer and waits for it, also without the directory of the language. Nobody calls it. */
bool FileReaderImpl_readNow(FileReaderImpl *, const char *path, void *buffer, s32 size)
{
    s32 request, result;
    FileSystem *files = fileSystem();
#ifdef VERSION_SCPS_15096
    if (!FileSystem_readFile(files, &request, path, buffer, 0, size))
#else
    if (!FileSystem_readFile(files, &request, path, buffer, 0, size, 0))
#endif
        return false;
    if (!FileSystem_wait(files, request, 1, 0)) {
        FileSystem_release(files, request);
        return false;
    }
    FileSystem_getResult(files, request, &result);
    if (result < 0) {
        FileSystem_release(files, request);
        return false;
    }
    FileSystem_release(files, request);
    return true;
}

void FileReaderImpl_setDirectory(FileReaderImpl *self, const char *path)
{
    self->directory = path;
}

const char *FileReaderImpl_getDirectory(FileReaderImpl *self)
{
    return self->directory.c_str();
}

void FileReaderImpl_endPreload(FileReaderImpl *self);

/*
 * Reads the whole files that were asked for. With wait != 0 all of them, otherwise one step for the first one; then the
 * result says whether all are done.
 *
 * When the size of a file is known, its allocator gives the memory. If that is not enough, the preloaded files are given up
 * first. A preloaded file is copied, and only what is missing is read. A file that ends in ".sz" is packed: it is unpacked
 * in its place, which has to grow for this, and entered again under its name without that ending.
 *
 * A task that has failed is not taken from the queue: with wait != 0 the loop then never ends.
 */
s32 FileReaderImpl_updateTasks(FileReaderImpl *const self, u8 wait)
{
    if (wait) {
        while (!self->tasks.empty()) {
            FileReadTask *task = self->tasks.front();
            FileReadTask_run(task, 1);
            if (task->state == TASK_KNOWS_SIZE) {
                FileData *file = task->target;
                s32 size = task->status.size;
                file->size = size;
                if (file->allocator->getFree() < size)
                    FileReaderImpl_endPreload(self);
                file->data = file->allocator->alloc(size, FileRead_getNameWithoutDirectory(task->path));
                s32 isPartial = -1;
                s32 index = 0;
                if (self->preload)
                    index = FilePreload_find(self->preload, task->path.c_str(), &isPartial);
                if (isPartial == 0) {
                    FilePreload_copy(self->preload, index, file->data, size);
                    task->state = TASK_DONE;
                } else {
                    if (isPartial == 1) {
                        s32 copied = FilePreload_copy(self->preload, index, file->data, size);
                        FileReadTask_read(task, (u8 *)file->data + copied, copied, size - copied);
                    } else {
                        FileReadTask_read(task, file->data, 0, size);
                    }
                    FileReadTask_run(task, 1);
                }
            }
            if (task->state == TASK_DONE) {
                if (task->path.rfind(".sz") == task->path.size() - 3) {
                    FileData *file = task->target;
                    s32 size = gzinf_getUnpackedSize(file->data);
                    void *data = file->allocator->dorealloc(file->data, size);
                    if (!data) {
                        FileReaderImpl_endPreload(self);
                        data = file->allocator->dorealloc(file->data, size);
                        if (!data)
                            MemoryManager_walkUsed();
                    }
                    file->data = data;
                    gzinf_unpackInPlace(data, file->size, size);
                    file->size = size;
                    string directory(task->path);
                    directory.erase(directory.rfind("/"));
                    FileMap *files = self->directories.find(directory)->second;
                    string name(task->path, task->path.rfind("/") + 1);
                    FileMap::iterator packed = files->find(name);
                    files->erase(packed);
                    name.resize(name.size() - 3);
                    (*files)[name] = file;
                }
                task->target->state = FILE_DATA_LOADED;
                delete task;
                self->tasks.pop();
            }
        }
        return 1;
    }
    if (self->tasks.empty())
        return 1;
    FileReadTask *task = self->tasks.front();
    FileReadTask_run(task, 0);
    if (task->state == TASK_KNOWS_SIZE) {
        FileData *file = task->target;
        s32 size = task->status.size;
        file->size = size;
        if (file->allocator->getFree() < size)
            FileReaderImpl_endPreload(self);
        file->data = file->allocator->alloc(size, FileRead_getNameWithoutDirectory(task->path));
        s32 isPartial = -1;
        s32 index = 0;
        if (self->preload)
            index = FilePreload_find(self->preload, task->path.c_str(), &isPartial);
        if (isPartial == 0) {
            FilePreload_copy(self->preload, index, file->data, size);
            task->state = TASK_DONE;
        } else {
            if (isPartial == 1) {
                s32 copied = FilePreload_copy(self->preload, index, file->data, size);
                FileReadTask_read(task, (u8 *)file->data + copied, copied, size - copied);
                FileReadTask_run(task, 0);
            } else {
                FileReadTask_read(task, file->data, 0, size);
                FileReadTask_run(task, 0);
            }
        }
    }
    if (task->state == TASK_DONE) {
        if (task->path.rfind(".sz") == task->path.size() - 3) {
            FileData *file = task->target;
            s32 size = gzinf_getUnpackedSize(file->data);
            void *data = file->allocator->dorealloc(file->data, size);
            if (data) {
                file->data = data;
            } else {
                FileReaderImpl_endPreload(self);
                data = file->allocator->dorealloc(file->data, size);
                file->data = data;
            }
            gzinf_unpackInPlace(data, file->size, size);
            file->size = size;
            string directory(task->path);
            directory.erase(directory.rfind("/"));
            FileMap *files = self->directories.find(directory)->second;
            string name(task->path, task->path.rfind("/") + 1);
            FileMap::iterator packed = files->find(name);
            files->erase(packed);
            name.resize(name.size() - 3);
            (*files)[name] = file;
        }
        task->target->state = FILE_DATA_LOADED;
        delete task;
        self->tasks.pop();
    }
    return self->tasks.empty();
}

/* Whether no whole file is left to read. */
u8 FileReaderImpl_isLoaded(FileReaderImpl *self, u8 wait)
{
    if (wait)
        FileReaderImpl_updateTasks(self, 1);
    return self->tasks.empty();
}

/* Asks the disc whether there is such a file, and waits for the answer. */
bool FileReaderImpl_exists(FileReaderImpl *self, const char *path)
{
    FileSystem *files = fileSystem();
    string relative;
    if (*path == '/')
        relative = path + 1;
    else
        relative = self->directory + "/" + path;
    s32 request, result;
    FileStatus status;
#ifdef VERSION_SCPS_15096
    FileSystem_getInfo(files, &request, (string(fileRootPath) + relative).c_str(), &status);
#else
    string full(fileRootPath);
    full += relative;
    FileRead_selectSharedLanguage(full);
    FileSystem_getInfo(files, &request, full.c_str(), &status);
#endif
    if (FileSystem_wait(files, request, 1, 0) == 1) {
        FileSystem_getResult(files, request, &result);
        FileSystem_release(files, request);
        return result >= 0;
    }
    return 0;
}

u8 FileReaderImpl_isPreloaded(FileReaderImpl *self, u8 wait);

/* Finds the entry of a file or makes a new one, and puts the file into the queue if it is new. A file "x.sz" that was
 * unpacked is found as "x". With later = 0 everything that is waiting is read first, also the preloaded files. */
void *FileReaderImpl_load(FileReaderImpl *self, const char *file, FileReadAllocator *allocator, s32 later)
{
    if (later == 0) {
        FileReaderImpl_isPreloaded(self, 1);
        FileReaderImpl_updateTasks(self, 1);
    }
    void *data = 0;
    string path, directory, name;
    if (*file == '/')
        path = file + 1;
    else
        path = self->directory + "/" + file;
    if (path[0] == '/')
        path.erase(0, 1);
    string::size_type slash = path.rfind("/");
    if (slash != string::npos) {
        directory = path.substr(0, slash);
        name = path.substr(slash + 1);
    } else {
        directory = "/";
        name = path;
    }
    DirectoryMap::iterator at;
    at = self->directories.find(directory);
    if (at == self->directories.end()) {
        self->directories[directory] = new FileMap;
        at = self->directories.find(directory);
    }
    FileMap *files = at->second;
    FileMap::iterator known;
    known = files->find(name);
    if (known == files->end()) {
        string::size_type ending = name.rfind(".sz", name.size() - 3);
        if (ending != string::npos) {
            string unpacked(name);
            unpacked.erase(unpacked.size() - 3, 3);
            known = files->find(unpacked);
            if (known != files->end())
                name.swap(unpacked);
        }
    }
    if (known == files->end()) {
        (*files)[name] = new FileData(allocator);
        known = files->find(name);
    }
    FileData *found = known->second;
    if (found->state == FILE_DATA_LOADED)
        return found->data;
    if (found->state == FILE_DATA_NEW) {
        FileReadTask *task = new FileReadTask(path.c_str());
        task->target = found;
        self->tasks.push(task);
        found->state = FILE_DATA_QUEUED;
    }
    if (later == 0) {
        FileReaderImpl_updateTasks(self, 1);
        data = found->data;
    }
    return data;
}

/* Loads all files of a directory. For this it becomes the current directory for a moment. The directory has to exist: the
 * result of DirInfo_read is not looked at, and without it the number of entries is not set. */
bool FileReaderImpl_loadDirectory(FileReaderImpl *self, const char *path, FileReadAllocator *allocator, s32 later)
{
    if (!later) {
        FileReaderImpl_isPreloaded(self, 1);
        FileReaderImpl_updateTasks(self, 1);
    }
    string full;
    if (path != 0) {
        if (path[0] == '/')
            full = path + 1;
        else
            full = self->directory + "/" + path;
    } else {
        full = self->directory;
    }
    DirInfo info;
    DirInfo_read(&info, full);
    string before(self->directory);
    FileReaderImpl_setDirectory(self, full.c_str());
    for (s32 i = 0; i < info.count; i++) {
        FileStatus *entry = info.entries + i;
        if (entry->mode & FILE_STATUS_IS_FILE) {
            const char *name = info.names[i];
            FileReaderImpl_load(self, name, allocator, later);
        }
    }
    FileReaderImpl_setDirectory(self, before.c_str());
    if (!later)
        FileReaderImpl_updateTasks(self, 1);
    return 1;
}

/* Frees a file and its entry; the directory goes away with its last file. */
bool FileReaderImpl_free(FileReaderImpl *self, const char *file)
{
    string path, directory, name;
    if (*file == '/')
        path = file + 1;
    else
        path = self->directory + "/" + file;
    if (path[0] == '/')
        path.erase(0, 1);
    string::size_type slash = path.rfind("/");
    if (slash != string::npos) {
        directory = path.substr(0, slash);
        name = path.substr(slash + 1);
    } else {
        directory = "/";
        name = path;
    }
    DirectoryMap::iterator at;
    at = self->directories.find(directory);
    if (at == self->directories.end())
        return 0;
    FileMap *files = at->second;
    FileMap::iterator known;
    known = files->find(name);
    if (known == files->end())
        return 0;
    FileData *found = known->second;
    found->release();
    delete found;
    files->erase(known);
    if (files->size() == 0) {
        delete files;
        self->directories.erase(at);
    }
    return 1;
}

/* Frees all files of a directory. */
bool FileReaderImpl_freeDirectory(FileReaderImpl *const self, const char *directory)
{
    string path;
    if (directory) {
        if (directory[0] == '/')
            path = directory + 1;
        else
            path = self->directory + "/" + directory;
    } else {
        path = self->directory;
    }
    if (path[0] == '/')
        path.erase(0, 1);
    DirectoryMap::iterator at;
    at = self->directories.find(path);
    if (at != self->directories.end()) {
        FileMap *files = at->second;
        FileMap::iterator it = files->begin();
        /* matching device: the first test stands outside of the loop, and the iterator moves through a reference. */
        FileMap::iterator &next = it;
        bool more = it != files->end();
        if (more) {
            do {
                FileData *file = it->second;
                file->release();
                delete file;
                ++next;
            } while (it != files->end());
        }
        delete files;
        self->directories.erase(at);
        return 1;
    }
    return 0;
}

/* Lists the files of a directory that the reader knows, sorted by name. A file that is still in the queue is listed too, with 0
 * as its data. */
bool FileReaderImpl_listDirectory(FileReaderImpl *self, FileList *list, const char *directory, const char *extension)
{
    FileList_clear(list);
    string path;
    if (directory != 0) {
        if (*directory == '/')
            path = directory + 1;
        else
            path = self->directory + "/" + directory;
    } else {
        path = self->directory;
    }
    if (path[0] == '/')
        path.erase(0, 1);
    DirectoryMap::iterator at;
    at = self->directories.find(path);
    if (at != self->directories.end()) {
        FileMap *files = at->second;
        FileMap::iterator it = files->begin();
        /* matching device: the first test stands outside of the loop. */
        bool more = it != files->end();
        if (more) {
            do {
                FileListEntry entry(it->first.c_str(), it->second->data, it->second->size);
                if (extension == 0 || *extension == '*' || strcmp(entry.extension.c_str(), extension) == 0)
                    list->state->entries.push_back(entry);
            } while (++it != files->end());
        }
        return 1;
    }
    return 0;
}

/* matching device: the game takes the smaller of two numbers with an instruction for vectors. */
static inline s32 smaller(s32 a, s32 b)
{
    typedef int Vector __attribute__((vector_size(16)));
    Vector vector;
    s32 result;
    asm("pminw %0,%1,%2" : "=r"(vector) : "r"(a), "r"(b));
    asm("sll %0,%1,0" : "=r"(result) : "r"(vector));
    return result;
}

/* Takes memory for preloaded files if there is none yet: the largest free piece of the heap except 384 KB, at most 2 MB, from
 * the end of the heap. Returns 0 if they would get less than 512 KB. */
s32 FileReaderImpl_beginPreload(FileReaderImpl *self)
{
    if (self->preload)
        return 1;
    s32 size = MemoryManager_getLargestFree() - 0x60000;
    if (size < 0x80000)
        return 0;
    size = smaller(size, 0x200000);
    void *buffer = MemoryManager_allocateAtEnd(size);
    if (buffer) {
        self->preload = new FilePreload(buffer, size);
        return 1;
    }
    return 0;
}

/* Puts a file on the list of preloaded files. The path has to begin with a slash, or the file is not found later. The result is
 * always false, as that of the next function. */
bool FileReaderImpl_preload(FileReaderImpl *self, const char *path)
{
    if (FileReaderImpl_beginPreload(self))
        FilePreload_add(self->preload, path);
    return 0;
}

/* Puts all files of a directory on the list of preloaded files. */
bool FileReaderImpl_preloadDirectory(FileReaderImpl *self, const char *path)
{
    if (!FileReaderImpl_beginPreload(self))
        return 0;
    string full;
    if (path != 0) {
        if (path[0] == '/')
            full = path + 1;
        else
            full = self->directory + "/" + path;
    } else {
        full = self->directory;
    }
    DirInfo info;
    DirInfo_read(&info, full);
    for (s32 i = 0; i < info.count; ++i) {
        FileStatus *entry = info.entries + i;
        if (entry->mode & FILE_STATUS_IS_FILE)
            FilePreload_add(self->preload, (string("/") + full + "/" + info.names[i]).c_str());
    }
    return 0;
}

/* One step for each kind of file except the open file, which only its user asks. */
void FileReaderImpl_update(FileReaderImpl *self)
{
    if (self->preload)
        FilePreload_update(self->preload, 0);
    for (s32 i = 0; i < MAX_CHUNK_FILES; i++) {
        if (self->chunkFiles[i])
            ChunkFile_update(self->chunkFiles[i], 0);
    }
    FileReaderImpl_updateTasks(self, 0);
}

/* Gives the memory of the preloaded files back. Files that have already been begun are read to their end first. */
void FileReaderImpl_endPreload(FileReaderImpl *self)
{
    if (self->preload) {
        FilePreload_removeNew(self->preload);
        FileReaderImpl_isPreloaded(self, 1);
        MemoryManager_freeAtEnd(self->preload->buffer);
        delete self->preload;
        self->preload = 0;
    }
}

/* Whether all preloaded files are read; true if there are none. */
u8 FileReaderImpl_isPreloaded(FileReaderImpl *self, u8 wait)
{
    u8 done = 1;
    if (self->preload) {
        if (wait) {
            while (!FilePreload_isDone(self->preload))
                FilePreload_update(self->preload, wait);
            done = 1;
        } else {
            done = FilePreload_isDone(self->preload);
        }
    }
    return done;
}

/* One step for each chunk file. The result is true if one of them has nothing left to read, or if there are none. */
bool FileReaderImpl_updateChunkFiles(FileReaderImpl *self, u8 wait)
{
    bool idle = false;
    s32 open = 0;
    for (s32 i = 0; i < MAX_CHUNK_FILES; ++i) {
        ChunkFile *file = self->chunkFiles[i];
        if (file) {
            idle |= ChunkFile_update(file, wait);
            ++open;
        }
    }
    if (!open)
        idle = true;
    return idle;
}

s32 FileReaderImpl_openChunkFile(FileReaderImpl *self, const char *path, FileReadAllocator *allocator, s32 headSize,
                                 s32 chunkSize, s32 count)
{
    for (s32 i = 0; i < MAX_CHUNK_FILES; ++i) {
        if (!self->chunkFiles[i]) {
            self->chunkFiles[i] = new ChunkFile(path, allocator, headSize, chunkSize, count, 0);
            return i;
        }
    }
    return -1;
}

/* Returns false if this place was empty. */
bool FileReaderImpl_closeChunkFile(FileReaderImpl *self, s32 file)
{
    bool closed = false;
    ChunkFile *open = self->chunkFiles[file];
    if (open) {
        delete open;
        self->chunkFiles[file] = 0;
        closed = true;
    }
    return closed;
}

void FileReaderImpl_requestChunk(FileReaderImpl *self, s32 file, s32 chunk)
{
    ChunkFile_requestChunk(self->chunkFiles[file], chunk);
}

u8 FileReaderImpl_releaseChunk(FileReaderImpl *self, s32 file, s32 chunk)
{
    return ChunkFile_releaseChunk(self->chunkFiles[file], chunk);
}

void *FileReaderImpl_getChunk(FileReaderImpl *self, s32 file, s32 chunk)
{
    return ChunkFile_getChunk(self->chunkFiles[file], chunk);
}

void *FileReaderImpl_getChunkFileHead(FileReaderImpl *self, s32 file)
{
    return ChunkFile_getHead(self->chunkFiles[file]);
}

void FileReaderImpl_setChunkSize(FileReaderImpl *self, s32 file, s32 chunkSize, s32 count, s32 packedSize)
{
    ChunkFile_setChunkSize(self->chunkFiles[file], chunkSize, count, packedSize);
}

/* Opens a file and waits for it. path is the whole path on the disc, with the directory of the language.
 * partStart, partEnd: the bytes where the sound begins and ends if it stands in a larger file; 0 and 0 for the whole file (the
 * Japanese version does not have them). Returns the place in openFiles, or a number below 0 if no place is free or the system
 * reports an error. */
#ifdef VERSION_SCPS_15096
s32 FileReaderImpl_openFile(FileReaderImpl *self, const char *path)
#else
s32 FileReaderImpl_openFile(FileReaderImpl *self, const char *path, s32 partStart, s32 partEnd)
#endif
{
    for (s32 i = 0; i < MAX_OPEN_FILES; ++i) {
        if (!self->openFiles[i]) {
            s32 request, handle;
            FileSystem *files = fileSystem();
#ifdef VERSION_SCPS_15096
            if (!FileSystem_openOnDisc(files, &request, path, OPEN_READ_ONLY, OPEN_RIGHTS))
#else
            string full(path);
            FileRead_selectSharedLanguage(full);
            if (!FileSystem_openOnDisc(files, &request, full.c_str(), OPEN_READ_ONLY, OPEN_RIGHTS, partStart, partEnd))
#endif
                return -1;
            FileSystem_wait(files, request, 1, 0);
            FileSystem_getResult(files, request, &handle);
            FileSystem_release(files, request);
            if (handle < 0)
                return handle;
            OpenFile *file = new OpenFile;
            file->request = -1;
            file->handle = handle;
            file->result = -1;
            self->openFiles[i] = file;
            return i;
        }
    }
    return -1;
}

/* The functions of the open file do nothing for a number below 0, so a file that could not be opened needs no check. */
u8 FileReaderImpl_closeFile(FileReaderImpl *self, s32 file)
{
    u8 closed = 0;
    if (file >= 0) {
        OpenFile *open = self->openFiles[file];
        OpenFile_close(open);
        delete open;
        self->openFiles[file] = 0;
        closed = 1;
    }
    return closed;
}

s32 FileReaderImpl_getFileHandle(FileReaderImpl *self, s32 file)
{
    s32 handle = -1;
    if (file >= 0)
        handle = self->openFiles[file]->handle;
    return handle;
}

u8 FileReaderImpl_readFile(FileReaderImpl *self, s32 file, void *buffer, s32 size, u8 toIop)
{
    u8 started = 0;
    if (file >= 0)
        started = OpenFile_read(self->openFiles[file], buffer, size, toIop);
    return started;
}

u8 FileReaderImpl_isFileReady(FileReaderImpl *self, s32 file)
{
    u8 ready = 0;
    if (file >= 0)
        ready = OpenFile_update(self->openFiles[file], 0);
    return ready;
}

u8 FileReaderImpl_seekFile(FileReaderImpl *self, s32 file, s32 offset, s32 whence)
{
    u8 started = 0;
    if (file >= 0)
        started = OpenFile_seek(self->openFiles[file], offset, whence);
    return started;
}

}

FileReader::FileReader() : impl(new FileReaderImpl), defaultAllocator(new FileReadDefaultAllocator)
{
}

extern "C" {
#ifndef VERSION_SCPS_15096
/* Whether there is a file of its own for each language under this path. The directories of the table are there only once for
 * several languages, except the stages and music named here. The Japanese version does not have this. */
s32 FileRead_isPerLanguage(const string &path)
{
    const char **directory = fileSharedDirectories;
    if (path.find("/stage/boss") != string::npos || path.find("/stage/travel_") != string::npos ||
        path.find("/stage/space_") != string::npos || path.find("/stage/specter") != string::npos)
        return 1;
    if (path.find("/sound/bgm/p_") != string::npos)
        return 1;
    for (; *directory; ++directory) {
        if (path.find(*directory) != string::npos)
            return 0;
    }
    return 1;
}

/* The path begins with "debug/" and the directory of a language (fileRootPath). For German, Spanish, French and Italian (5 to
 * 8) a file that several languages share lies in "uk", for the demo discs of these languages (10 to 13) in "uk2"; their own
 * directories have names of three letters. */
void FileRead_selectSharedLanguage(string &path)
{
    switch (language_current) {
    case 5:
    case 6:
    case 7:
    case 8:
        if (!FileRead_isPerLanguage(path))
            path.replace(6, 2, "uk");
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        if (!FileRead_isPerLanguage(path))
            path.replace(6, 3, "uk2");
        break;
    }
}
#endif

/* The functions of the reader. Most of them only hand the call on to the object behind it. */
void FileReader_setLanguage(FileReader *, const char *language)
{
    sprintf(fileRootPath, "debug/%s/", language);
}

void FileReader_setDirectory(FileReader *self, const char *path)
{
    FileReaderImpl_setDirectory(self->impl, path);
}

const char *FileReader_getDirectory(FileReader *self)
{
    return FileReaderImpl_getDirectory(self->impl);
}

void *FileReader_load(FileReader *self, const char *path, FileReadAllocator *allocator, s32 later)
{
    return FileReaderImpl_load(self->impl, path, allocator, later);
}

s32 FileReader_exists(FileReader *self, const char *path)
{
    return FileReaderImpl_exists(self->impl, path);
}

s32 FileReader_loadDirectory(FileReader *self, const char *path, FileReadAllocator *allocator, s32 later)
{
    return FileReaderImpl_loadDirectory(self->impl, path, allocator, later);
}

s32 FileReader_free(FileReader *self, const char *path)
{
    return FileReaderImpl_free(self->impl, path);
}

s32 FileReader_freeDirectory(FileReader *self, const char *path)
{
    return FileReaderImpl_freeDirectory(self->impl, path);
}

s32 FileReader_listDirectory(FileReader *self, FileList *list, const char *path, const char *extension)
{
    return FileReaderImpl_listDirectory(self->impl, list, path, extension);
}

s32 FileReader_preload(FileReader *self, const char *path)
{
    return FileReaderImpl_preload(self->impl, path);
}

s32 FileReader_preloadDirectory(FileReader *self, const char *path)
{
    return FileReaderImpl_preloadDirectory(self->impl, path);
}

FileReadAllocator *FileReader_getDefaultAllocator(FileReader *self)
{
    return self->defaultAllocator;
}

void FileReader_update(FileReader *self)
{
    FileReaderImpl_update(self->impl);
}

void FileReader_endPreload(FileReader *self)
{
    FileReaderImpl_endPreload(self->impl);
}

s32 FileReader_isPreloaded(FileReader *self, u8 wait)
{
    return FileReaderImpl_isPreloaded(self->impl, wait);
}

s32 FileReader_openChunkFile(FileReader *self, const char *path, FileReadAllocator *allocator, s32 headSize, s32 chunkSize,
                             s32 count)
{
    return FileReaderImpl_openChunkFile(self->impl, path, allocator, headSize, chunkSize, count);
}

s32 FileReader_closeChunkFile(FileReader *self, s32 file)
{
    return FileReaderImpl_closeChunkFile(self->impl, file);
}

void FileReader_requestChunk(FileReader *self, s32 file, s32 chunk)
{
    FileReaderImpl_requestChunk(self->impl, file, chunk);
}

s32 FileReader_releaseChunk(FileReader *self, s32 file, s32 chunk)
{
    return FileReaderImpl_releaseChunk(self->impl, file, chunk);
}

void *FileReader_getChunk(FileReader *self, s32 file, s32 chunk)
{
    return FileReaderImpl_getChunk(self->impl, file, chunk);
}

s32 FileReader_updateChunkFiles(FileReader *self, u8 wait)
{
    return FileReaderImpl_updateChunkFiles(self->impl, wait);
}

void *FileReader_getChunkFileHead(FileReader *self, s32 file)
{
    return FileReaderImpl_getChunkFileHead(self->impl, file);
}

void FileReader_setChunkSize(FileReader *self, s32 file, s32 chunkSize, s32 count, s32 packedSize)
{
    FileReaderImpl_setChunkSize(self->impl, file, chunkSize, count, packedSize);
}

#ifdef VERSION_SCPS_15096
s32 FileReader_openFile(FileReader *self, const char *path)
{
    return FileReaderImpl_openFile(self->impl, path);
}
#else
s32 FileReader_openFile(FileReader *self, const char *path, s32 partStart, s32 partEnd)
{
    return FileReaderImpl_openFile(self->impl, path, partStart, partEnd);
}
#endif

s32 FileReader_closeFile(FileReader *self, s32 file)
{
    return FileReaderImpl_closeFile(self->impl, file);
}

s32 FileReader_readFile(FileReader *self, s32 file, void *buffer, s32 size, u8 toIop)
{
    return FileReaderImpl_readFile(self->impl, file, buffer, size, toIop);
}

s32 FileReader_isFileReady(FileReader *self, s32 file)
{
    return FileReaderImpl_isFileReady(self->impl, file);
}

s32 FileReader_getFileHandle(FileReader *self, s32 file)
{
    return FileReaderImpl_getFileHandle(self->impl, file);
}

s32 FileReader_seekFile(FileReader *self, s32 file, s32 offset, s32 whence)
{
    return FileReaderImpl_seekFile(self->impl, file, offset, whence);
}

s32 FileReader_isIdle(FileReader *self)
{
    return self->impl->tasks.empty();
}

s32 FileReader_isLoaded(FileReader *self, u8 wait)
{
    return FileReaderImpl_isLoaded(self->impl, wait);
}

/* The one reader of the game. */
FileReader *fileReader()
{
    static FileReader reader;
    return &reader;
}

}
