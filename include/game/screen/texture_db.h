#ifndef GAME_SCREEN_TEXTURE_DB_H
#define GAME_SCREEN_TEXTURE_DB_H

#include "game/name32_map.h"
#include "game/types.h"

/*
 * All textures that are in memory, by their names. Whoever loads a package enters its pictures here (TIM2 files, the picture format
 * of the PlayStation 2), and whoever draws asks for the number of a name. The number stays the same until the texture is removed.
 *
 * The data base does not copy the pixels: the TIM2 file has to stay in memory until its texture has been removed, and it is not
 * freed here. There is one data base, getTexDb(). The name of the class is from a text of the game.
 */

enum {
    TEXTURE_NOT_FOUND = -1,         /* in place of a number: there is no texture with this name */
    TEXTURE_PLACES = 0x200,         /* how many textures there can be */

    /* The numbers of the three buffers of the screen. They can be drawn like textures, but have no place in the table. */
    SCREEN_TEXTURE_FIRST = 0x800,
    SCREEN_TEXTURE_SHOWN = 0x800,   /* ".disp": the picture on the television */
    SCREEN_TEXTURE_DRAWN = 0x801,   /* ".draw": the picture that is being drawn */
    SCREEN_TEXTURE_DEPTH = 0x802,   /* ".z": the depth buffer */

    SCREEN_TEXTURE_WIDTH = 512      /* pixels; the height is pictureHeight */
};

/* GsTexture::upload: how the pixels come into the video memory (gsImage_addUpload). */
enum TextureUpload {
    UPLOAD_NOTHING_YET = 0,
    UPLOAD_PICTURE = 1,             /* each level in one piece */
    UPLOAD_PALETTE = 2,             /* only in a GsPalette */
    UPLOAD_STRIPS = 4,              /* columns 16 pixels wide, one behind the other in memory */
    /* The pixels are blocks of a picture as the decoder leaves them: 0x180 bytes for 16 * 16 pixels, the brightness of each one and two
     * colors for each 2 * 2. A program of the VU1 draws them into the texture; it gets the colors at the edges of the neighbors too. */
    UPLOAD_BLOCKS_A = 5,
    UPLOAD_BLOCKS_B = 6,            /* with another program, for films that Mpeg2Stream takes as interlaced */
    UPLOAD_NOTHING = 7              /* the texture has a place in the video memory, but nothing is sent there */
};

/* Formats of pixels, as the GS numbers them (PSM). */
enum TextureFormat {
    FORMAT_32 = 0,                  /* bits for each pixel */
    FORMAT_24 = 1,
    FORMAT_16 = 2,
    FORMAT_8 = 0x13,                /* with a palette */
    FORMAT_4 = 0x14
};

/* One size of a picture; the smaller ones are for the distance. */
struct GsTextureLevel {
    u64 bitbltbuf;                  /* 0x00: values for the registers of a transfer */
    u64 trxreg;                     /* 0x08 */
    void *pixels;                   /* 0x10: in the TIM2 file */
    u32 quadwords;                    /* 0x14: size, 16 bytes each */
    s32 address;                    /* 0x18: from the start of the texture in the video memory, 256 bytes each */
    s32 bufferWidth;                /* 0x1C: 64 pixels each */
};

/* A picture as the renderer wants it. The bits of the two registers are explained in the manual of the GS. */
struct GsTexture {
    void *place;                    /* 0x000: in the video memory, kept by the renderer; 0 while the texture is not there */
    s32 upload;                     /* 0x004 (TextureUpload) */
    s32 pages;                      /* 0x008: size in the video memory */
    s32 isFixed;                    /* 0x00C: 1 if it is always in the video memory; 0 for all from TIM2 files */
    u64 tex0Address : 14;           /* 0x010: register TEX0 */
    u64 tex0Width : 6;
    u64 format : 6;                 /* TextureFormat; always 0, the real format is in formatBits */
    u64 tex0Size : 8;
    u64 usesAlpha : 1;              /* TCC: 1 the alpha of the texture is used */
    u64 tex0Rest : 29;
    u64 tex1Low : 19;               /* 0x018: register TEX1 */
    u64 lodL : 2;                   /* L and K: from which distance the smaller levels are taken */
    u64 tex1Middle : 11;
    s64 lodK : 12;                  /* 1/16 of a level */
    u64 tex1High : 20;
    u64 formatBits;                 /* 0x020: register TEX2, written after TEX0: only the format, at the same bits */
    u64 miptbp1, miptbp2;           /* 0x028 */
    GsTextureLevel levels[7];       /* 0x038 */
    u32 levelCount;                 /* 0x118 */
    s32 width, height;              /* 0x11C: pixels */
    s32 unknown_124;
};

/* sizeof is 0x128. */

/* The colors of a picture with 4 or 8 bits. */
struct GsPalette {
    void *place;                    /* 0x00: as in GsTexture */
    s32 upload;                     /* 0x04 (TextureUpload) */
    s32 pages;                      /* 0x08 */
    s32 isFixed;                    /* 0x0C */
    u64 tex0;                       /* 0x10: the part of the register TEX0 about the palette */
    u64 formatBits;                 /* 0x18 */
    s32 paletteCount;               /* 0x20: how many palettes of 16 or 256 colors there are, one behind the other */
    s32 colorCount;                 /* 0x24 */
    s32 format;                     /* 0x28 (TextureFormat) */
    void *colors;                   /* 0x2C: in the TIM2 file, or an array of the owner */
};

/* sizeof is 0x30. */

union TextureName {
    char text[32];
    simd::Octaword name;
};

/*
 * One texture. Two files can have a texture with the same name: then they form a chain, only the first one is drawn, and when it is
 * removed the next one takes its place and its number.
 */
struct TextureEntry {
    TextureName name;               /* 0x00 */
    TextureEntry *next;             /* 0x20: the next one with this name */
    s32 number;                     /* 0x24: only right in the first one of the chain */
    const void *source;             /* 0x28: the TIM2 file or the colors that made it: tells those with the same name apart */
    GsTexture texture;              /* 0x30 */
    GsPalette palette;              /* 0x158 */
};

/* sizeof is 0x190. */

/* What the renderer sees of a texture; its place in the array is the number. */
struct TextureSlot {
    const char *name;               /* 0x00: "***empty***" for a free one */
    GsTexture *texture;             /* 0x04 */
    GsPalette *palette;             /* 0x08: 0 without one */
    s32 paletteNumber;              /* 0x0C: which of the palettes of the file is used; not 0 only for the font of the developers */
};

struct TextureSlots {
    TextureSlot *slots;             /* 0x00 */
    s32 count;                      /* 0x04: how many places there are */
    u16 *numbers;                   /* 0x08: from numbers[used] on: the free numbers */
    s32 used;                       /* 0x0C: how many places are taken */

    TextureSlot &at(s32 number)
    {
        TextureSlot *slot = slots;
        slot += number;
        return *slot;
    }
    s32 take(const TextureSlot &slot);
};

/* Memory for objects of one size, 32 at a time. */
struct TexturePool {
    s32 size, perBlock;             /* 0x00 */
    void *blocks;                   /* 0x08 */
    s32 unknown_0C;
};

struct TextureHider;

/* What is behind a TexDb. */
struct TextureTable : TextureSlots {
    TexturePool pool;               /* 0x10: of TextureEntry */
    NameMap byName;               /* 0x20: the first entry of each name */
    TextureHider *hider;            /* 0x24: made by TexDb_hideNames */
};

/* sizeof is 0x28. */

/* The data base for all others. */
struct TexDb {
    TextureTable *table;            /* 0x00 */

    /* Makes a TIM2 file with an empty picture of 32 bits. withoutPixels: only the header is written, otherwise all are black. The first
     * number is not used. See the warning in the source: the block of memory is much too small. */
    static void *createTM2(int unused, int width, int height, bool withoutPixels);
};

/* A register of the GS and its value. */
struct GsRegister {
    u64 value, address;
};

/* The registers with which a buffer of the screen is drawn as a texture. */
struct ScreenTexture {
    GsRegister tex0, tex1, clamp;
};

extern "C" {

extern s32 pictureHeight;              /* the height of the screen in pixels */

TexDb *getTexDb();
/* Once at the start of the game. debugFont: the TIM2 file of a font for the developers; the game gives 0. */
void TexDb_initialize(TexDb *self, const void *debugFont);

/* ---- entering and removing. The numbers that come back are those for all other functions. */

/* Enters a TIM2 file. If the name is there already, the file goes behind the first one of this name, or with inFront before it. The
 * same file twice is entered once. */
s32 TexDb_add(TexDb *self, const char *name, const void *tim2, s32 inFront);
/* A texture with the picture of another one, but with the palette of a TIM2 file. Does nothing if the name is there. */
void TexDb_addWithPalette(TexDb *self, const char *name, const char *picture, const void *tim2);
/* The same with an array of colors, which the caller can change while the texture is drawn. Returns the number. */
s32 TexDb_addWithColors(TexDb *self, const char *name, const char *picture, void *colors);
/* source: the file or the colors with which it was entered; 0: all that have this name. */
void TexDb_removeAt(TexDb *self, s32 number, const void *source);
void TexDb_remove(TexDb *self, const char *name, const void *source);

/* ---- finding. -1 if there is no such texture. ".disp", ".draw" and ".z" are the buffers of the screen. */

s32 TexDb_findText(TexDb *self, const char *name);
s32 TexDb_find(TexDb *self, const simd::Octaword *name);
const void *TexDb_getName(TexDb *self, s32 number);
s32 TexDb_getCount(TexDb *self);
/* Copies the names into an array with room for `room` of them; returns how many it has copied. No caller was found. */
s32 TexDb_getNames(TexDb *self, TextureName *out, s32 room);

/* ---- for the renderer */

/* Has to be done once. Some loaders do it again after they have entered textures, which changes nothing. */
void TexDb_giveToRenderer(TexDb *self);
/* Writes the numbers of the textures into the materials of a model, which know only their names. */
void TexDb_bindModel(TexDb *self, void *model);
/* Writes the registers for a buffer of the screen (its number) into a draw list and returns the new end of the list. */
u64 *TexDb_writeScreenTexture(TexDb *self, u64 *out, s32 number);

/* ---- one texture */

/* How the pixels are sent (TextureUpload). The first two are for films and pictures that the decoder of the console writes into the
 * texture; programB chooses UPLOAD_BLOCKS_B. */
void TexDb_uploadInStrips(TexDb *self, s32 number);
void TexDb_uploadInBlocks(TexDb *self, s32 number, s32 programB);
void TexDb_uploadNothing(TexDb *self, s32 number);
/* The addresses in main memory; 0 for a buffer of the screen. getColors: only for a texture that has a palette. */
void *TexDb_getPixels(TexDb *self, s32 number);
void *TexDb_getColors(TexDb *self, s32 number);
void TexDb_getSize(TexDb *self, s32 number, s32 *width, s32 *height);
/* The size in the video memory in pages of 8 KB, one of them for the palette. Too large for all formats but 32 bits, because it asks
 * for the format as TexDb_getFormat does. */
s32 TexDb_getPages(TexDb *self, s32 number);
/* A mistake of the original: reads the format in TEX0, where it is always 0. No caller was found. */
s32 TexDb_getFormat(TexDb *self, s32 number);
/* Bits of the registers TEX0 and TEX1, see GsTexture. No caller was found. */
s64 TexDb_getLodK(TexDb *self, s32 number);
s32 TexDb_getLodL(TexDb *self, s32 number);
s32 TexDb_usesAlpha(TexDb *self, s32 number);
void TexDb_setLodL(TexDb *self, s32 number, u64 value);
void TexDb_setLodK(TexDb *self, s32 number, u64 value);
void TexDb_setUsesAlpha(TexDb *self, s32 number, u64 value);

/* ---- for the developers */

/* Take the names away from all textures and give them back. No caller was found. */
void TexDb_hideNames(TexDb *self);
void TexDb_restoreNames(TexDb *self);
void TexDb_visitNames(TexDb *self);
void TexDb_freeTM2(void *tim2);
/* The smallest n for which 2 to the power of n is at least the value. */
u64 log2RoundedUp(s32 value);

/* ---- what is behind it */

void TextureSlots_construct(TextureSlots *self, s32 count);
void TextureTable_construct(TextureTable *self, const void *debugFont, s32 count);
s32 TextureTable_find(TextureTable *self, const simd::Octaword *name);
void TextureTable_remove(TextureTable *self, const char *name, const void *source);
s32 TextureTable_getNames(TextureTable *self, TextureName *out, s32 room);
void TextureTable_visitNames(TextureTable *self);
s32 TextureTable_addWithColors(TextureTable *self, const char *name, const char *picture, void *colors);
s32 TextureTable_addWithPalette(TextureTable *self, const char *name, const char *picture, const void *tim2);
s32 TextureTable_add(TextureTable *self, const char *name, const void *tim2, u8 inFront);
const void *TextureTable_getName(TextureTable *self, s32 number);
s32 TextureTable_enter(TextureTable *self, TextureEntry *entry, u8 inFront);
void TextureTable_load(TextureTable *self, TextureSlot *slot, TextureEntry *entry, const void *tim2);
/* The number of a buffer of the screen, or -1. */
s32 findScreenTexture(TextureTable *self, const simd::Octaword &name);
/* Pages of 8 KB for a picture of a format (TextureFormat); 0 for an unknown one. */
s32 getPicturePages(u32 format, s32 width, s32 height);

void ScreenTexture_construct_base(ScreenTexture *self, u64 page, u64 width, u64 height);
void ScreenTexture_construct(ScreenTexture *self, u64 page, u64 width, u64 height);

}

#endif
