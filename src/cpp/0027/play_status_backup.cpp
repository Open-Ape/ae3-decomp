// PlayStatusBackup::PlayStatusBackup() and PlayStatusBackup::_restore(bool) (names from the game's own debug texts at
// 0x006ED518 and 0x006ED558): keeps a compressed copy of the player's progress in memory, for a stage that is started
// again. Both copies of the constructor and of the destructor come from here. Member names are guesses.
#include "common.h"

void *operator new[](__SIZE_TYPE__) throw();

/* Compresses a block of memory with zlib. */
struct GZDeflator {
    char *m_data;
    int m_size;
    inline GZDeflator(const void *source, unsigned int size, int level);
    inline ~GZDeflator();
};

struct Player; /* the player's progress */
struct Table;  /* named values that are saved with it */

class PlayStatusBackup {
public:
    PlayStatusBackup();
    ~PlayStatusBackup();
    void _restore(bool tableOnly);

    char *data;
    u32 size;
};

extern "C" {
extern const char D_006ED518[]; /* "PlayStatusBackup::PlayStatusBackup()" */
extern const char D_006ED540[]; /* "PlayStatusBackup" */
extern const char D_006ED558[]; /* "void PlayStatusBackup::_restore(bool)" */
extern Player D_00649910;
void *func_0036EDAC(u32 size, const char *name, const char *function) throw();
void func_0036EDE8(void *) throw();
Table *func_002716BC() throw();
void func_0036C630(GZDeflator *, const void *source, u32 size, s32 level) throw();
void func_0036C74C(GZDeflator *) throw();
void func_0036CC44(const void *source, u32 size, void *target, u32 targetSize) throw(); /* uncompresses */
s32 func_003713C8(Table *, void *target) throw();        /* returns the number of bytes written */
s32 func_0026FCF0(Player *, void *target) throw();       /* returns the number of bytes written */
void func_00371388(Table *) throw();                     /* clears it */
s32 func_003713E0(Table *, const void *source) throw();  /* returns the number of bytes read */
void func_0026FB54(Player *) throw();                    /* clears it */
s32 func_00270144(Player *, const void *source) throw(); /* returns the number of bytes read */
}

inline GZDeflator::GZDeflator(const void *source, unsigned int size, int level)
{
    func_0036C630(this, source, size, level);
}
inline GZDeflator::~GZDeflator() { func_0036C74C(this); }

enum { WORK_BYTES = 0x10000 };

PlayStatusBackup::PlayStatusBackup()
{
    Table *table = func_002716BC();
    char *work = (char *)func_0036EDAC(WORK_BYTES, D_006ED540, D_006ED518);
    s32 used = func_003713C8(table, work);
    used += func_0026FCF0(&D_00649910, work + used);
    GZDeflator compressed(work, used, 6);
    func_0036EDE8(work);
    size = compressed.m_size;
    data = new char[size];
    __builtin_memcpy(data, compressed.m_data, size);
}

PlayStatusBackup::~PlayStatusBackup() { delete[] data; }

void PlayStatusBackup::_restore(bool tableOnly)
{
    Player *player = &D_00649910;
    Table *table = func_002716BC();
    char *work = (char *)func_0036EDAC(WORK_BYTES, D_006ED540, D_006ED558);
    func_0036CC44(data, size, work, WORK_BYTES);
    func_00371388(table);
    s32 used = func_003713E0(table, work);
    if (!tableOnly) {
        func_0026FB54(player);
        func_00270144(player, work + used);
    }
    func_0036EDE8(work);
}
