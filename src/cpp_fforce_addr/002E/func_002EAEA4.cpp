/* Clears the respawn state and the current area entries, then looks up the last area and the spawn tag of the player.
 * matching device: -fforce-addr keeps the addresses of the state and of the two entry tables in registers. */
#include "common.h"

/* The game's 32-byte name. Default member copies move it as two quadwords. */
struct Name {
    union {
        struct {
            u128 lo, hi;
        };
        char text[32];
    };
    Name() {}
    Name(const Name &other) { *this = other; }
};

/* The enumeration keeps the mode store independent of the integer stores around it; other values are unknown. */
enum Mode { MODE_NONE };

/* Field names are inferred. */
struct State {
    s32 f0;
    Mode mode;
    f32 value;
    s32 fC;
    Name name;
    s32 id;
    void clearName()
    {
        Name empty;
        empty.lo = 0;
        empty.hi = 0;
        name = empty;
    }
    State()
    {
        clearName();
        id = -1;
    }
};

struct Current { u128 id; bool valid; };
struct Number { u128 id; s32 value; };

extern Current D_00693E50[2];
extern Number D_00693E90[2];

extern "C" {
extern const Name D_00701190; /* player_spawn_tag */
extern const Name D_007011B0; /* mgs_last_area */
extern const Name D_007011D0; /* mgs_spawn_tag */
s32 func_00271764();
void *func_002716BC();
const Name *func_00207F78();
Name func_003714A0(s32, const Name &);
void func_003714F4(void *, const Name &, const Name &);
void func_00552FE0(State *, const Name &);
void func_002EAEA4();
}

inline State &GetState()
{
    static State s;
    return s;
}

static inline void reset(State &s)
{
    s.f0 = 0;
    s.clearName();
    s.mode = MODE_NONE;
    s.id = -1;
    D_00693E50[0].valid = false;
    D_00693E50[1].valid = false;
    D_00693E90[0].value = -1;
    D_00693E90[1].value = -1;
}

void func_002EAEA4()
{
    reset(GetState());
    s32 player = func_00271764();
    Name spawn = func_003714A0(player, Name(D_00701190));
    void *table = func_002716BC();
    func_003714F4(table, Name(D_007011B0), *func_00207F78());
    func_003714F4(table, Name(D_007011D0), spawn);
    func_00552FE0(&GetState(), Name(*func_00207F78()));
}
