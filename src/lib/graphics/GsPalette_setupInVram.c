#include "common.h"

/* Field names are guesses. The image object is the one gsImage_addUpload draws; type 2 is a palette image. */
typedef struct {
    void *unk0;
    s32 type;
    s32 unk8;
    s32 unkC;
    u64 tex0;
    u64 clutFormat;
    s32 id;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Image;

/* matching device: bit fields of one word, so their reads keep their place between the word stores. */
typedef struct {
    u32 id : 16;
    u32 unk2 : 16;
    u32 format : 8;
} ImageSource;

void GsPalette_releaseVram(void **);

/* Releases the image and sets it up as an empty palette image of the given format. */
s32 GsPalette_setupInVram(Image *image, const ImageSource *source)
{
    GsPalette_releaseVram(&image->unk0);
    image->id = source->id;
    image->unk8 = 0;
    image->unk24 = 0;
    image->unk2C = 0;
    image->unk28 = 0;
    /* GS TEX0 bits: CPSM from the source, PSM = PSMT8, CLD = 4. */
    image->tex0 = ((u64)source->format << 51) | (0x13ULL << 20) | (4ULL << 61);
    image->clutFormat = (u64)source->format << 51;
    image->type = 2;
    image->unkC = 1;
    return 0;
}
