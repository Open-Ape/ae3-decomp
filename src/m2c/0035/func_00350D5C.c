#include "common.h"

/* A sound name of up to 31 characters. */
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
s32 func_00350970();
s32 func_00350988();
Name func_00350C18(const char *, s32, s32, const char *);
Name Octaword_fromText(const char *);
s32 func_0031B7BC(Name);

/* Finds the sound for a player action. Without one for the current costume, the common one is used. */
s32 func_00350D5C(Request *out, const char *action, const Position *at)
{
    s32 found = 0;
    s32 handle = -1;
    s32 costume = func_00350988();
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
            made = func_00350C18(D_007131B0, func_00350970(), costume, action);
            name = made;
        }
        Name copy = name;
        handle = func_0031B7BC(copy);
        if (handle >= 0) {
            found = 1;
            break;
        }
        costume = 0;
    }
    if (!found) {
        made = func_00350C18(D_007131B0, func_00350970(), 0, "std_s_hand1");
        name = made;
        Name copy = name;
        handle = func_0031B7BC(copy);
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
