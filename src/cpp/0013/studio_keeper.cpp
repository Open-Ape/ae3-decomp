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
void *func_0036EDAC(u32 size, const char *name, const char *function);
FileManager *func_00252E1C();
s32 func_00252C18(FileManager *);
s32 func_00252C70(FileManager *, const char *path, s32, s32, s32, s32);
s32 func_00252CF0(FileManager *, u8);
Archive *func_00252D10(FileManager *, s32 archive);
void func_00252D28(FileManager *, s32 archive, s32, s32, s32);
s32 func_001317A4(studioKeeper *, u8);
void func_0036EDE8(void *);
s32 func_00252CD8(FileManager *, s32 archive, s32 set);
void func_00252C88(FileManager *, s32 archive); /* closes it */
void func_0026E704(StudioSet *, s32);
void func_0026EA7C(StudioSet *);
void func_0026E7D8(StudioSet *);
void func_00131778(studioKeeper *); /* clears the list of sound effects */
}

studioKeeper::studioKeeper()
{
    effects = (s8 *)func_0036EDAC(D_006A59F8->frames, D_006C7F10, D_006C7EF0);
    FileManager *files = func_00252E1C();
    archive = func_00252C70(files, D_006C7F18, func_00252C18(func_00252E1C()), 64, -1, -1);
    func_00252CF0(files, 1);
    Archive *opened = func_00252D10(files, archive);
    func_00252D28(files, archive, opened->field14, 1, opened->field18);
    state = 0;
    set = 0;
    func_001317A4(this, 0);
    func_00131778(this);
}

studioKeeper::~studioKeeper()
{
    func_0036EDE8(effects);
    FileManager *files = func_00252E1C();
    if (state != 0) {
        StudioSet loaded;
        func_0026E704(&loaded, func_00252CD8(files, archive, set));
        func_0026EA7C(&loaded);
        func_0026E7D8(&loaded);
    }
    func_00252C88(files, archive);
}
