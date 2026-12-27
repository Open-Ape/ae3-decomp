#include "common.h"

extern "C" char D_007142C0[];
extern "C" s32 std_throw_out_of_range(const char *) throw();

struct Str {
    char *p;
    u32 size() const { return ((u32 *)p)[-3]; }
    const char &at(u32 n) const
    {
        if (n >= size())
            std_throw_out_of_range(D_007142C0);
        return p[n];
    }
};

/* Tells by the beginning of a sound name whether it is the voice of the player character, which exists for the boy and
 * for the girl. */
extern "C" s32 sound_isPlayerVoiceName(const Str &s)
{
    if (s.at(0) == 'p')
        return 1;
    if (s.at(0) == 'P' && s.at(1) == 'l' && s.at(2) == 'y' && s.at(3) == 'V' && s.at(4) == 'c' && s.at(5) == 'e')
        return 1;
    if (s.at(0) == 'P' && s.at(1) == 'C' && s.at(2) == '_' && s.at(3) == 'V' && s.at(4) == 'O')
        return 1;
    return 0;
}
