// studioKeeper::studioKeeper() (name from the game's own debug text at 0x006C7EF0): makes the list of sound effects
// of a cinema scene, one entry per frame, and opens the archive of the studio sets. Both copies of the constructor
// and of the destructor come from here. Member names are guesses.
#include "cinema_clock.h"

struct Archive {
    u8 pad00[0x14];
    s32 field14, field18;
};

struct FileManager;

/* The loaded data of a set. */
struct StudioSet { u8 unknown[0x10]; };

class studioKeeper {
public:
    studioKeeper();
    ~studioKeeper();

    s32 state;   /* 0 while no set is loaded */
    s32 archive; /* handle of the archive */
    s32 set;     /* number of the set in the archive */
    s8 *effects;
};

extern "C" {
extern const char D_006C7EF0[]; /* "studioKeeper::studioKeeper()" */
extern const char D_006C7F10[]; /* "se data" */
extern const char D_006C7F18[]; /* "/cinema/static/str/studio_sel.bin" */
void *MemoryManager_allocate(u32 size, const char *name, const char *function);
FileManager *fileReader();
s32 FileReader_getDefaultAllocator(FileManager *);
s32 FileReader_openChunkFile(FileManager *, const char *path, s32, s32, s32, s32);
s32 FileReader_updateChunkFiles(FileManager *, u8);
Archive *FileReader_getChunkFileHead(FileManager *, s32 archive);
void FileReader_setChunkSize(FileManager *, s32 archive, s32, s32, s32);
s32 studioKeeper_showAuditionRoom(studioKeeper *, u8);
void MemoryManager_free(void *);
s32 FileReader_getChunk(FileManager *, s32 archive, s32 set);
void FileReader_closeChunkFile(FileManager *, s32 archive); /* closes it */
void ArchiveReader_construct(StudioSet *, s32);
void ArchiveReader_removeResources(StudioSet *);
void ArchiveReader_destruct(StudioSet *);
void studioKeeper_init(studioKeeper *); /* clears the list of sound effects */
}

studioKeeper::studioKeeper()
{
    effects = (s8 *)MemoryManager_allocate(D_006A59F8->frames, D_006C7F10, D_006C7EF0);
    FileManager *files = fileReader();
    archive = FileReader_openChunkFile(files, D_006C7F18, FileReader_getDefaultAllocator(fileReader()), 64, -1, -1);
    FileReader_updateChunkFiles(files, 1);
    Archive *opened = FileReader_getChunkFileHead(files, archive);
    FileReader_setChunkSize(files, archive, opened->field14, 1, opened->field18);
    state = 0;
    set = 0;
    studioKeeper_showAuditionRoom(this, 0);
    studioKeeper_init(this);
}

studioKeeper::~studioKeeper()
{
    MemoryManager_free(effects);
    FileManager *files = fileReader();
    if (state != 0) {
        StudioSet loaded;
        ArchiveReader_construct(&loaded, FileReader_getChunk(files, archive, set));
        ArchiveReader_removeResources(&loaded);
        ArchiveReader_destruct(&loaded);
    }
    FileReader_closeChunkFile(files, archive);
}
