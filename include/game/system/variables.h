#ifndef GAME_SYSTEM_VARIABLES_H
#define GAME_SYSTEM_VARIABLES_H

#include "game/system/name_map.h"

/*
 * Variables with names, as the scripts of the stages and the state of the game use them: whole numbers, and texts of up to 31
 * characters. A number and a text can have the same name. They are created by the first value that they get; one that nobody
 * has set is 0 or an empty text.
 *
 * All variables of one object can be written as text, which goes into the saved games. Each line holds one of them, the
 * numbers first, with all values in hexadecimal digits:
 *     name number
 *     name word word word word word word word word        (the 32 bytes of a text)
 * Each line needs its line end, also the last one. A byte 0 is the end.
 */
struct VariableStore {
    NameMap numbers;            /* 0x00: the values are s32 * in numberPool */
    NameMap texts;              /* 0x04: the values are simd::Octaword * in textPool */
    MemoryPool numberPool;      /* 0x08 */
    MemoryPool textPool;        /* 0x18 */
};

/* sizeof is 0x28. */

struct Variables {
    VariableStore *store;
};

extern "C" {
void Variables_construct(Variables *self);
void Variables_destruct(Variables *self);
/* Forgets all variables. */
void Variables_clear(Variables *self);

s32 Variables_getNumber(Variables *self, const simd::Octaword *name);
void Variables_setNumber(Variables *self, const simd::Octaword *name, s32 value);
simd::Octaword Variables_getText(Variables *self, const simd::Octaword *name);
void Variables_setText(Variables *self, const simd::Octaword *name, const simd::Octaword *value);

/* Writes all variables as text; returns the number of bytes with the 0 at the end. With out = 0 it only counts them. */
s32 Variables_write(Variables *self, char *out);
/* Reads such a text; variables that are not in it keep their value. Returns the number of bytes with the 0 at the end, or -1 at the
 * first line that has neither 2 nor 9 words. A value with a wrong digit is not noticed: then it goes on reading at address 0. */
s32 Variables_read(Variables *self, const char *text);
}

#endif
