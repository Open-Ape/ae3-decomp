#include "common.h"

/* A name of up to 31 characters. */
typedef struct {
    u128 lo, hi;
} Name;

typedef struct {
    f32 x, y, z;
} Position;

typedef struct {
    Name name;
    Position at;
    s32 handle;
} Request;

extern const char D_007131B0[];
/* matching device: the signed length keeps the compiler from replacing the call with its builtin. */
s32 strncmp(const char *, const char *, s32);
s32 player_getCharacter();
s32 player_getCostume();
Name playerFile_make(const char *, s32, s32, const char *);
Name Octaword_fromText(const char *);
s32 motion_findByName(Name);

/* Finds the motion for an action of the player, first for the current costume, then the common one. Without both it takes
 * std_s_hand1 and returns 0. */
s32 playerMotion_find(Request *out, const char *action, const Position *at)
{
    s32 found = 0;
    s32 handle = -1;
    s32 costume = player_getCostume();
    u8 full = strncmp(action, "pl_", 3) == 0;
    Name name, made;
    if (full) {
        made = Octaword_fromText(action);
        name = made;
    }
    s32 tries = 1;
    if (costume)
        tries = 2;
    for (; tries > 0; --tries) {
        if (!full) {
            made = playerFile_make(D_007131B0, player_getCharacter(), costume, action);
            name = made;
        }
        Name copy = name;
        handle = motion_findByName(copy);
        if (handle >= 0) {
            found = 1;
            break;
        }
        costume = 0;
    }
    if (!found) {
        made = playerFile_make(D_007131B0, player_getCharacter(), 0, "std_s_hand1");
        name = made;
        Name copy = name;
        handle = motion_findByName(copy);
    }
    Request request;
    /* matching device: an unused name keeps the retail frame size. */
    Name spare[1];
    request.name = name;
    request.at = *at;
    request.handle = handle;
    *out = request;
    return found;
}
