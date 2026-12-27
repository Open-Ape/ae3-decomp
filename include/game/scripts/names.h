#ifndef GAME_SCRIPTS_NAMES_H
#define GAME_SCRIPTS_NAMES_H

#include "game/types.h"

/* A name of up to 31 letters, written as a text. */
union Name32 {
    char text[32];
    simd::Octaword name;
};

/* The same where it is used: stage.name == NAME32("changeArea"). Each place has a constant of its own, as in retail: a text
 * in quotes would be there only once for the whole file. */
#define NAME32(letters) \
    (({ \
        struct Constant { \
            static inline const simd::Octaword &name() \
            { \
                static const Name32 constant = {letters}; \
                return constant.name; \
            } \
        }; \
        &Constant::name(); \
    })[0])

/* A name of up to 15 letters: getPlayer()->query(NAME16("player")). */
#ifndef NAME16
union Name16 {
    char text[16];
    u128 name;
};
#define NAME16(letters) (((const Name16){letters}).name)
#endif

#endif
