/*
 * The files that are in memory while the game runs: those of the stage, of the player, of the costume and of the RC car
 * (include/game/files/main_data.h). The reading itself is the work of the FileReader.
 */
#include "game/files/main_data.h"
#include "game/system/memory_manager.h"
#include "game/system/preference.h"
#include "name_compare.h"

using simd::Octaword;

struct Archive;

extern "C" {
char *strcpy(char *to, const char *from);
char *strncpy(char *to, const char *from, u32 size);
int strcmp(const char *, const char *);
int snprintf(char *to, u32 size, const char *format, ...);

void PackageReader_construct(Archive *self, void *data);              /* makes it from the loaded file */
void PackageReader_destruct(Archive *self);                          /* deletes it, but not the data */
void PackageReader_addResources(Archive *self);                          /* enters each file into the table for its type */
void PackageReader_removeResources(Archive *self);                          /* takes them out again */

/* Enters the textures for effects (".eft") of one directory and the effects (".eff") of another one into a group. The
 * groups are "static", "costume_nrm", "costume"; every other name stands for the group of the stage. */
void effects_loadPacks(const char *textureDirectory, const char *effectDirectory, const char *group);
void effects_unloadPacks(const char *group);                      /* removes a group of effects */

extern struct StageFilePaths {
    char directory[128];                                    /* of the present stage */
    char file[128];                                         /* only for a moment: a file that is freed */
} stageFilePaths;
extern char preloadedDirectory[128];
}

/* A name as a global variable. Its constructor does nothing, but because of it the compiler makes a function that runs when
 * the program starts, and the executable has this function. */
struct GlobalName : Octaword {
    GlobalName() {}
    void operator=(const Octaword &name) { Octaword::operator=(name); }
};

/* The stage whose files are preloaded; empty after a preload by path. */
extern "C" {
extern GlobalName preloadedStage;
}

/* matching device: StaticDataBufferImpl::holds is the same, but only as a method does it match there. */
static inline bool operator==(const Octaword &a, const Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

/* A loaded archive (".pck"): one block of memory with many files. open only looks at the block and close leaves it where it is.
 * The class belongs to the area of the models. */
struct Archive {
    void *state;                            /* 0x00 */
    u8 unknown_04[12];

    void open(void *data) { PackageReader_construct(this, data); }
    void close() { PackageReader_destruct(this); }
    void enterAll() { PackageReader_addResources(this); }
    void removeAll() { PackageReader_removeResources(this); }
};

/* Goes through the files that FileReader_listDirectory has put into the list. */
/* matching device: a class around FileList. With FileList itself the address of the list is not kept in a register. */
struct FileIterator {
    FileList files;

    bool atEnd() { return FileList_atEnd(&files); }
    void next() { FileList_next(&files); }
    void *getData() { return FileList_getData(&files); }
};

/* ---- PackDirectory ---- */

PackDirectory::PackDirectory(const char *path)
{
    Archive archive;
    FileReader *reader = fileReader();
    strcpy(this->path, path);
    FileReader_loadDirectory(reader, path, FileReader_getDefaultAllocator(reader), 0);
    FileIterator archives;
    FileReader_listDirectory(reader, &archives.files, path, "pck");
    for (; !archives.atEnd(); archives.next()) {
        archive.open(archives.getData());
        archive.enterAll();
        archive.close();
    }
}

PackDirectory::~PackDirectory()
{
    Archive archive;
    FileReader *reader = fileReader();
    FileIterator archives;
    FileReader_listDirectory(reader, &archives.files, path, "pck");
    for (; !archives.atEnd(); archives.next()) {
        archive.open(archives.getData());
        archive.removeAll();
        archive.close();
    }
    FileReader_freeDirectory(reader, path);
}

/* ---- StaticDataBuffer ---- */

inline StaticDataBufferImpl::StaticDataBufferImpl(const char *tag, int size, const char *parent, const char *effectGroup)
    : state(STATIC_DATA_EMPTY),
      memory((u8 *)MemoryManager_allocate(size, tag, __PRETTY_FUNCTION__))
{
    allocator.begin = memory;
    allocator.next = memory;
    allocator.last = 0;
    allocator.size = size;
    this->parent = parent;
    this->effectGroup = effectGroup;
}

inline void StaticDataBufferImpl::enterArchives()
{
    Archive archive;
    if (effectGroup != 0)
        effects_loadPacks(path, path, effectGroup);
    FileIterator archives;
    FileReader_listDirectory(fileReader(), &archives.files, path, "pck");
    for (; !archives.atEnd(); archives.next()) {
        archive.open(archives.getData());
        archive.enterAll();
        archive.close();
    }
    state = STATIC_DATA_ENTERED;
}

inline void StaticDataBufferImpl::removeArchives()
{
    Archive archive;
    if (effectGroup != 0)
        effects_unloadPacks(effectGroup);
    FileIterator archives;
    FileReader_listDirectory(fileReader(), &archives.files, path, "pck");
    for (; !archives.atEnd(); archives.next()) {
        archive.open(archives.getData());
        archive.removeAll();
        archive.close();
    }
    state = STATIC_DATA_LOADED;
}

inline void StaticDataBufferImpl::freeFiles()
{
    FileReader_freeDirectory(fileReader(), path);
    FileReadBufferAllocator_clear(&allocator);
    state = STATIC_DATA_EMPTY;
}

inline bool StaticDataBufferImpl::holds(const Octaword &other) const
{
    return sameName(other.lo, name.lo) && sameName(other.hi, name.hi);
}

/* matching device: the first half of a name as a struct. The compiler takes its accesses as independent of those of other
 * types and may move them. */
struct NameHalf {
    u64 letters[2];
} __attribute__((aligned(16)));

/* Asks the reader for the files. The buffer has to be empty. */
inline void StaticDataBufferImpl::request(const Octaword &newName, u8 later)
{
    /* matching device: the copy is not used any more; probably the name was handed over by value. */
    Octaword copy;
    u128 hi = newName.hi;
    copy.hi = hi;
    u128 lo = newName.lo;
    *(NameHalf *)&copy.lo = *(const NameHalf *)&newName.lo;

    const char *directory = parent;
    name.lo = lo;
    name.hi = hi;
    snprintf(path, sizeof(path), "%s/%s", directory, (const char *)&name);
    FileReader_loadDirectory(fileReader(), path, &allocator, later != 0);
    state = later ? STATIC_DATA_QUEUED : STATIC_DATA_LOADED;
}

StaticDataBuffer::StaticDataBuffer(const char *tag, int size, const char *parent, const char *effectGroup)
    : impl(new StaticDataBufferImpl(tag, size, parent, effectGroup))
{
}

StaticDataBuffer::~StaticDataBuffer()
{
    delete impl;
}

/* matching device: it stands behind its only user. In front of it, the compiler would put it in the place of the call. */
inline StaticDataBufferImpl::~StaticDataBufferImpl()
{
    if (state == STATIC_DATA_ENTERED)
        removeArchives();
    if (state == STATIC_DATA_LOADED)
        freeFiles();
    MemoryManager_free(memory);
}

void StaticDataBuffer_load(StaticDataBuffer *self, const Octaword &name, u8 later)
{
    if (self->impl->state == STATIC_DATA_ENTERED) {
        if (self->impl->holds(name))
            return;
        self->impl->removeArchives();
        self->impl->freeFiles();
    } else if (self->impl->state == STATIC_DATA_LOADED) {
        if (self->impl->holds(name)) {
            if (later)
                self->impl->state = STATIC_DATA_QUEUED;     /* finishLoad enters the archives */
            else
                self->impl->enterArchives();
            return;
        }
        self->impl->freeFiles();
    }
    self->impl->request(name, later);
    if (!later)
        self->impl->enterArchives();
}

s32 StaticDataBuffer_finishLoad(StaticDataBuffer *self)
{
    if (self->impl->state == STATIC_DATA_QUEUED) {
        if (!FileReader_isIdle(fileReader()))
            return 0;
        self->impl->state = STATIC_DATA_LOADED;
        self->impl->enterArchives();
    }
    return 1;
}

/* If the files are still being read, this waits for them. */
void StaticDataBuffer_removeArchives(StaticDataBuffer *self)
{
    if (self->impl->state == STATIC_DATA_ENTERED) {
        self->impl->removeArchives();
    } else if (self->impl->state == STATIC_DATA_QUEUED) {
        FileReader_isLoaded(fileReader(), 1);
        self->impl->state = STATIC_DATA_LOADED;
    }
}

Octaword *StaticDataBuffer_getName(StaticDataBuffer *self)
{
    return &self->impl->name;
}

char *StaticDataBuffer_getPath(StaticDataBuffer *self)
{
    return self->impl->path;
}

/* ---- Start and end of the game ---- */

static inline Octaword noStage()
{
    Octaword name;
    name.lo = 0;
    name.hi = 0;
    return name;
}

void staticDataBuffers_create()
{
    playerDataBuffer = new StaticDataBuffer("player", 0x280000, "/player", "costume_nrm");
    costumeDataBuffer = new StaticDataBuffer("costume", 0x140000, "/player", "costume");
    rcCarDataBuffer = new StaticDataBuffer("rccar", 0x19000, "/player", 0);
    preloadedStage = noStage();
}

void staticDataBuffers_destroy()
{
    delete playerDataBuffer;
    playerDataBuffer = 0;
    delete costumeDataBuffer;
    costumeDataBuffer = 0;
    delete rcCarDataBuffer;
    rcCarDataBuffer = 0;
}

void staticFiles_load()
{
    staticFiles = new PackDirectory("/static");
}

void staticFiles_free()
{
    delete staticFiles;
    staticFiles = 0;
}

/* ---- The stage ---- */

#define STAGE_EFFECTS "maindata"

void stageFiles_loadDirectory(const char *path)
{
    stageFiles = new PackDirectory(strncpy(stageFilePaths.directory, path, sizeof(stageFilePaths.directory)));
    effects_loadPacks(path, path, STAGE_EFFECTS);
}

void stageFiles_load(const char *stage)
{
    snprintf(stageFilePaths.directory, sizeof(stageFilePaths.directory), "/stage/%s", stage);
    stageFiles = new PackDirectory(stageFilePaths.directory);
    effects_loadPacks(stageFilePaths.directory, stageFilePaths.directory, STAGE_EFFECTS);
    snprintf(stageFilePaths.file, sizeof(stageFilePaths.file), "%s/%s", stageFilePaths.directory, "area.eff");
    FileReader_free(fileReader(), stageFilePaths.file);
}

void stageFiles_free()
{
    effects_unloadPacks(STAGE_EFFECTS);
    delete stageFiles;
    stageFiles = 0;
}

/* Frees one file of the stage. */
static inline void freeStageFile(FileReader *files, char *path, const char *format, const char *directory, const char *name)
{
    snprintf(path, sizeof(stageFilePaths.file), format, directory, name);
    FileReader_free(files, path);
}

void stageFiles_freeSetupFiles()
{
    const char *directory = stageFilePaths.directory;
    const char *format = "%s/%s";
    char *path = stageFilePaths.file;
    FileReader *files = fileReader();
    freeStageFile(files, path, format, directory, "placeholder.plc");
    freeStageFile(files, path, format, directory, "monkeydb.xml");
    freeStageFile(files, path, format, directory, "exdb.pck");
    freeStageFile(files, path, format, directory, "area.luc");
    freeStageFile(files, path, format, directory, "actionseq.asq");
}

const char *stageFiles_getDirectory()
{
    return stageFilePaths.directory;
}

/* ---- Preloading ---- */

/* A mistake of the original: stageFiles_endPreload does not clear preloadedDirectory. If the same path comes next, it is taken
 * as preloaded although the memory is given back; then the files are only read later, when they are loaded. */

void stageFiles_preloadDirectory(const char *path)
{
    if (preference_disable_preload)
        return;
    if (strcmp(preloadedDirectory, path) == 0)
        return;
    FileReader_endPreload(fileReader());
    const char *directory = strncpy(preloadedDirectory, path, sizeof(preloadedDirectory));
    FileReader_preloadDirectory(fileReader(), directory);
    preloadedStage = noStage();
}

void stageFiles_preload(const Octaword *stage)
{
    if (preference_disable_preload)
        return;
    if (*stage == preloadedStage)
        return;
    FileReader_endPreload(fileReader());
    snprintf(preloadedDirectory, sizeof(preloadedDirectory), "/stage/%s", (const char *)stage);
    FileReader_preloadDirectory(fileReader(), preloadedDirectory);
    preloadedStage = *stage;
}

void stageFiles_endPreload()
{
    FileReader_endPreload(fileReader());
    preloadedStage = noStage();
}

/* The files that were not freed are still known to the reader and are not read again. area.eff, which stageFiles_load
 * has freed, comes back too and stays. */
void stageFiles_reload()
{
    FileReader *files = fileReader();
    FileReader_endPreload(files);
    FileReader_loadDirectory(files, stageFilePaths.directory, FileReader_getDefaultAllocator(files), 0);
}

extern "C" {

/* The constructor of preloadedStage, which does nothing. */
void preloadedStage_initGlobals(s32 construct, s32 priority)
{
}

void preloadedStage_construct()
{
    preloadedStage_initGlobals(1, 0xFFFF);
}
}
