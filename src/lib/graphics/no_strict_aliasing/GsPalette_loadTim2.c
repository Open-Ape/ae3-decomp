/* GsPalette_loadTim2: palette setup from a TIM2 picture, the counterpart of GsTexture_loadTim2 for the CLUT. Returns 0xB when
   the picture has no palette. */
#include "common.h"

/* The picture header is the one in GsTexture_loadTim2.c. */
typedef struct {
    u32 totalSize;     /* 0x00 */
    u32 clutSize;      /* 0x04 */
    u32 imageSize;     /* 0x08 */
    u16 headerSize;    /* 0x0C */
    u16 clutColors;    /* 0x0E */
    u8 pictFormat;     /* 0x10 */
    u8 mipMapTextures; /* 0x11 */
    u8 clutType;       /* 0x12 */
    u8 imageType;      /* 0x13 */
} Tim2Picture;

/* Field names are inferred. */
typedef struct {
    void *buf;   /* 0x00 */
    s32 ready;   /* 0x04 */
    s32 blocks;  /* 0x08 */
    s32 fixed;   /* 0x0C */
    u64 tex0;    /* 0x10 */
    u64 cpsm;    /* 0x18 */
    s32 rows;    /* 0x20 */
    s32 colors;  /* 0x24 */
    s32 psm;     /* 0x28 */
    void *data;  /* 0x2C */
} Clut;

/* GS TEX0 fields */
#define TEX0_PSM(x) ((u64)(x) << 20)
#define TEX0_CPSM(x) ((u64)(x) << 51)
#define TEX0_CLD(x) ((u64)(x) << 61)

void GsPalette_releaseVram(Clut *);
Tim2Picture *tim2_getPictureHeader(void *, s32);
void *tim2_getPalette(Tim2Picture *);
s32 gs_getVramBitsPerPixel(s32);

s32 GsPalette_loadTim2(Clut *clut, void *tim2, s32 index, u8 alpha)
{
    Tim2Picture *ph;
    s32 type, image, psm, stored, cpsm, colors, result;

    GsPalette_releaseVram(clut);
    ph = tim2_getPictureHeader(tim2, index);
    type = ph->clutType & 0x1F;
    image = ph->imageType;
    result = 0xB;
    if (type != 0) {
        /* matching device: the 24 and 32-bit cases set both variables, which keeps the comparison result in a
           register of its own before it is copied to psm. */
        if (type == 1)
            psm = alpha ? 0xA : 2;
        else if (type == 2)
            psm = stored = 1;
        else
            psm = stored = 0;

        /* The GS has no 24-bit palette: it is read as 32-bit. */
        if (psm == 1) {
            cpsm = 0;
            stored = 1;
        } else {
            cpsm = psm;
            stored = psm;
        }
        clut->psm = stored;

        if (image == 4)
            clut->rows = (ph->clutColors + 0xF) >> 4;
        else if (image == 5)
            clut->rows = (ph->clutColors + 0xFF) >> 8;
        colors = ph->clutColors;
        clut->colors = colors;
        clut->data = tim2_getPalette(ph);
        clut->blocks = (u32)(colors * gs_getVramBitsPerPixel(cpsm) + 0xFFFF) >> 16;
        clut->tex0 = TEX0_CPSM(cpsm) | (TEX0_PSM(0x13) | TEX0_CLD(4));
        clut->cpsm = TEX0_CPSM(cpsm);
        clut->ready = 2;
        clut->fixed = 0;
        result = 0;
    }
    return result;
}
