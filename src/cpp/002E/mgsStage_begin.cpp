/* Clears the respawn state and the current area entries, then looks up the last area and the spawn tag of the player. */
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
s32 getAreaValues();
void *getGameValues();
const Name *stage_getAreaName();
Name Variables_getText(s32, const Name &);
void Variables_setText(void *, const Name &, const Name &);
void MGSAlert_startAmbience(State *, const Name &);
void mgsStage_begin();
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

void mgsStage_begin()
{
    reset(GetState());
    s32 player = getAreaValues();
    Name spawn = Variables_getText(player, Name(D_00701190));
    void *table = getGameValues();
    Variables_setText(table, Name(D_007011B0), *stage_getAreaName());
    Variables_setText(table, Name(D_007011D0), spawn);
    MGSAlert_startAmbience(&GetState(), Name(*stage_getAreaName()));
}
