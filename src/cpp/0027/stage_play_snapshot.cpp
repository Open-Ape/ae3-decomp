// Starts a stage: clears the stage table and the registry, resets the player and saves a new play status backup.
#include "common.h"

struct Name { s128 lo, hi; };
struct Table;

struct Registry {
    void *slots[16];
    s32 count;
};
struct Player {
    u8 pad[0xC];
    s32 field0C;
    f32 field10;
};
struct Handle {
    void *data;
    s32 size;
    inline Handle();  // serializes the player
    inline ~Handle(); // frees the data
};
struct Snapshot {
    u8 data[0x54];
    inline Snapshot(s32 mode, Player *player, const char *stage);
};
struct Backup {
    Handle *handle;
    Snapshot *snapshot;
};

extern "C" {
extern s8 D_0072D470, D_0072D478;
extern Backup D_0072D468;
extern Registry D_00772670;
extern Player D_00649910;
extern const char D_006ED430[], D_006ED440[], D_006ED450[], D_006ED460[];
Table *func_002716BC();
Table *func_00271710();
void func_00371388(Table *);
void func_0035AB88(Name *, const char *);
void func_00371424(Table *, const Name &, s32);
void func_00517E14(void **, void **, void **);
void func_00518328(void *);
void func_002715B0(const char *);
void func_0026FAA0(Player *, f32);
void func_00271964(Handle *);                                        // Handle destructor
void func_0027187C(Handle *) throw();                                // Handle constructor
void func_00517E94(Snapshot *, s32, Player *, const char *) throw(); // Snapshot constructor
void func_0051840C(Table *);
void _ZdlPv(void *);
}

inline Handle::Handle() { func_0027187C(this); }
inline Handle::~Handle() { func_00271964(this); }
inline Snapshot::Snapshot(s32 mode, Player *player, const char *stage) { func_00517E94(this, mode, player, stage); }

// A stage without a mode keeps no snapshot.
static inline Snapshot *create(s32 mode, Player *player, const char *stage)
{
    if (mode == 0)
        return 0;
    return new Snapshot(mode, player, stage);
}

extern "C" void func_00270B24(const char *stage, s32 mode)
{
    if (!D_0072D470) {
        D_0072D470 = 1;
        D_0072D468.handle = 0;
        D_0072D468.snapshot = 0;
    }
    Backup *backup = &D_0072D468;
    Player *player = &D_00649910;
    Name key;
    func_00371388(func_00271710());

    Table *table = func_00271710();
    func_0035AB88(&key, D_006ED430);
    func_00371424(table, key, mode);

    if (!D_0072D478) {
        s32 empty = 0;
        D_00772670.count = 0;
        func_00517E14(D_00772670.slots, D_00772670.slots + 16, (void **)&empty);
        D_0072D478 = 1;
    }
    Registry *registry = &D_00772670;
    for (void **slot = registry->slots; slot != registry->slots + 16 && *slot; ++slot) {
        void *obj = *slot;
        if (obj) {
            func_00518328(obj);
            _ZdlPv(obj);
        }
        *slot = 0;
    }
    registry->count = 0;

    func_002715B0(stage);
    if (player->field10 != 0.0f)
        func_0026FAA0(player, 100.0f);
    player->field10 = 0.0f;
    player->field0C = 0;

    table = func_00271710();
    func_0035AB88(&key, D_006ED440);
    func_00371424(table, key, -1);
    table = func_00271710();
    func_0035AB88(&key, D_006ED450);
    func_00371424(table, key, -1);
    table = func_00271710();
    func_0035AB88(&key, D_006ED460);
    func_00371424(table, key, 2);

    delete backup->handle;
    backup->handle = new Handle;
    Snapshot *&snapshot = backup->snapshot;
    snapshot = create(mode, player, stage);
    if (mode == 4)
        func_0051840C(func_002716BC());
}
