/*
 * One function of stage_walls.cpp, in C.
 * matching device: only here, with the masks that do not change anything, the arguments get the registers of the original.
 */
#include "common.h"

typedef struct { s32 count; s32 *characters; } CharacterFlags;
typedef struct { u8 corners[0x40]; s32 attribute; u8 pad44[0xC]; } FoundTriangle;
typedef struct { FoundTriangle *entries; s32 count; } WallContacts;
typedef struct { u8 unknown_00[0x20]; char flags[0xE0]; } WallAttribute;

/* The four characters mean cliff, fall down, slippery, ninja: the bits of WallFlag (stage_walls.h) in this order. */
extern const char D_006EF4A8[];
extern s8 wallContactCharacters_made;
extern CharacterFlags wallContactCharacters;

void LetterFlags_construct(CharacterFlags *self, const char *characters);
s32 LetterFlags_parse(CharacterFlags *self, const char *text);
void atexit(void (*function)(void));     /* atexit */
void wallContactCharacters_destruct(void);
const WallAttribute *getWallAttribute();

static inline CharacterFlags *getCharacters(void)
{
    if (wallContactCharacters_made == 0) {
        LetterFlags_construct(&wallContactCharacters, D_006EF4A8);
        wallContactCharacters_made = 1;
        atexit(wallContactCharacters_destruct);
    }
    return &wallContactCharacters;
}

#define SAME(number) (((number) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu)

/* WallFlag bits of one of the found triangles. */
void WallContacts_getFlags(const WallContacts *self, s32 index)
{
    CharacterFlags *characters = getCharacters();
    s32 behind;
    index = SAME(SAME((&self->entries[index])->attribute));
    behind = -0x20;     /* the texts of the flags begin 0x20 behind the beginning of the row */
    /* the result is that of the last call */
    LetterFlags_parse(characters, (const char *)getWallAttribute(SAME(index)) - behind);
}
