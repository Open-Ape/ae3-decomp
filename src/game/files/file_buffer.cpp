/*
 * FileBuffer: a whole file in memory, read at once by its constructor. The header says how it is used. The second half of the
 * original file, the lines of a text file, is in file_buffer/file_lines.cpp, because it needs the standard library.
 */
#include "game/files/file_buffer.h"
#include "game/files/file_system.h"
#include "game/system/memory_manager.h"

extern "C" {
extern FileBufferAllocator *FileBuffer_defaultAllocator;
extern const char D_006DB3E0[];     /* "virtual void* MemoryManagerFileBufferAllocator::alloc(int, const char*)" */

void FlushCache(s32 mode);
}

void *MemoryManagerFileBufferAllocator::alloc(int size, const char *name)
{
    return MemoryManager_allocate(size, name, D_006DB3E0);
}

void MemoryManagerFileBufferAllocator::free(void *block)
{
    MemoryManager_free(block);
}

extern "C" {
FileBufferAllocator *FileBuffer_getDefaultAllocator()
{
    if (FileBuffer_defaultAllocator == 0)
        FileBuffer_defaultAllocator = new MemoryManagerFileBufferAllocator;
    return FileBuffer_defaultAllocator;
}

const char *FileBuffer_getFileName(const char *path)
{
    const char *slash = 0;
    for (const char *p = path; *p; ++p) {
        if (*p == '/')
            slash = p;
    }
    return slash ? slash + 1 : path;
}

}

/* fileSystem() of the header. */
static inline FileSystem *files()
{
    s8 *exists = &theFileSystemExists;
    /* matching device: an empty loop, left over from something that only the debug version did. With the address taken
     * before it, it sets the order of the code. */
    while (0) { }
    if (!*exists) {
        FileSystem_construct(&theFileSystem);
        *exists = 1;
    }
    return &theFileSystem;
}

/*
 * Asks for the size, takes the memory, and reads. If the reading fails, data becomes 0 again but size stays. Mistakes of the
 * original: when a request cannot be sent, it goes on with the number of that request; then a block can be freed twice.
 */
FileBuffer::FileBuffer(const char *path, FileBufferAllocator *allocator, bool needsKind)
    : data(0), size(0), allocator(allocator)
{
    FileInfo info;
    s32 request;
    s32 result;

    FileSystem *system = files();
    FlushCache(0);
    system->getInfo(&request, path, &info);
    if (!FileSystem_wait(system, request, true, 0))
        FileSystem_release(system, request);
    system->getResult(request, &result);
    FileSystem_release(system, request);
    if (result < 0)
        return;
    if (needsKind && info.mode == 0)
        return;

    size = info.size;
    data = (char *)allocator->alloc(size, FileBuffer_getFileName(path));
    if (data == 0)
        return;
    FlushCache(0);
#ifdef VERSION_SCPS_15096
    if (!FileSystem_readFile(system, &request, path, data, 0, size))
        allocator->free(data);
#else
    if (!FileSystem_readFile(system, &request, path, data, 0, size, false))
        allocator->free(data);
#endif
    if (!FileSystem_wait(system, request, true, 0)) {
        allocator->free(data);
        FileSystem_release(system, request);
    }
    system->getResult(request, &result);
    FileSystem_release(system, request);
    if (result < 0) {
        allocator->free(data);
        data = 0;
    }
}

FileBuffer::~FileBuffer()
{
    allocator->free(data);
}
